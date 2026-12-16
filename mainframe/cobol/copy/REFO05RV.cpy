      * ==================================================================
      * COPYBOOK : REFO05RV - APAC1OFFSHORE REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFO05RV.
           05  REFO-REC-TYPE        PIC X(2).
           05  REFO-REFERRAL-NO           PIC X(12).
           05  REFO-OFFSHORE-REF          PIC X(10).
           05  REFO-PORT-OF-LOADING       PIC X(5).
           05  REFO-STATUS-CODE           PIC X(3).
           05  REFO-LINE-COUNT            PIC S9(9) COMP.
           05  REFO-PERIL-CODE            PIC X(4).
           05  REFO-CARGO-CLASS           PIC X(4).
           05  REFO-VOYAGE-REF            PIC X(16).
           05  REFO-SURVEYOR-REF          PIC X(12).
           05  REFO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  REFO-CREATED-BY            PIC X(12).
           05  REFO-REMARKS               PIC X(120).
           05  REFO-FILLER          PIC X(35).
