pipeline {
    agent any

    stages {
        stage('Configure') {
            steps {
                sh 'rm -rf build'
                sh 'cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DQUANTRISK_WARNINGS_AS_ERRORS=ON'
            }
        }

        stage('Build') {
            steps {
                sh 'cmake --build build --parallel'
            }
        }

        stage('Test') {
            steps {
                sh 'ctest --test-dir build --output-on-failure --output-junit test-results.xml'
            }
        }
    }

    post {
        always {
            junit allowEmptyResults: true, testResults: 'build/test-results.xml'
        }
        success {
            echo 'All tests passed.'
        }
        failure {
            echo 'Build or tests failed. Check the stage that turned red.'
        }
    }
}