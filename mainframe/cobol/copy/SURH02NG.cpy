      * ==================================================================
      * COPYBOOK : SURH02NG - NORDIC HULL SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURH02NG.
           05  SURH-REC-TYPE        PIC X(2).
           05  SURH-SURVEYOR-NO           PIC X(12).
           05  SURH-HULL-REF              PIC X(16).
           05  SURH-CANCELLED-FLAG        PIC X.
           05  SURH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SURH-COUNTRY-CODE          PIC X(2).
           05  SURH-CARGO-CLASS           PIC X(4).
           05  SURH-LINE-COUNT            PIC S9(9) COMP.
           05  SURH-SURVEYOR-REF          PIC X(12).
           05  SURH-STATUS-CODE           PIC X(3).
           05  SURH-PRIORITY              PIC S9(9) COMP.
           05  SURH-REMARKS               PIC X(120).
           05  SURH-CURRENCY-CODE         PIC X(3).
           05  SURH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SURH-PERIL-CODE            PIC X(4).
           05  SURH-FILLER          PIC X(20).
