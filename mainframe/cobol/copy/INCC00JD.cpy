      * ==================================================================
      * COPYBOOK : INCC00JD - CARGO INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCC00JD.
           05  INCC-REC-TYPE        PIC X(2).
           05  INCC-INCIDENT-NO           PIC X(12).
           05  INCC-CARGO-REF             PIC X(16).
           05  INCC-VOYAGE-REF            PIC X(16).
           05  INCC-APPROVED-FLAG         PIC X.
           05  INCC-CONTACT-EMAIL         PIC X(80).
           05  INCC-INSURED-NAME          PIC X(60).
           05  INCC-BROKER-REF            PIC X(14).
           05  INCC-TREATY-REF            PIC X(12).
           05  INCC-CREATED-BY            PIC X(12).
           05  INCC-FILLER          PIC X(17).
