      * ==================================================================
      * COPYBOOK : CLAP006P - PROJECT CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAP006P.
           05  CLAP-REC-TYPE        PIC X(2).
           05  CLAP-CLAIM-NO              PIC X(12).
           05  CLAP-PROJECT-REF           PIC X(10).
           05  CLAP-BROKER-REF            PIC X(14).
           05  CLAP-VESSEL-NAME           PIC X(40).
           05  CLAP-UPDATED-TS            PIC X(26).
           05  CLAP-EFFECTIVE-DATE        PIC 9(8).
           05  CLAP-EFFECTIVE-DATE-R REDEFINES CLAP-EFFECTIVE-DATE.
               10  CLAP-YYYY  PIC 9(4).
               10  CLAP-MM    PIC 99.
               10  CLAP-DD    PIC 99.
           05  CLAP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAP-STATUS-CODE           PIC X(3).
           05  CLAP-CREATED-TS            PIC X(26).
           05  CLAP-CANCELLED-FLAG        PIC X.
           05  CLAP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAP-CONTACT-EMAIL         PIC X(80).
           05  CLAP-APPROVED-FLAG         PIC X.
           05  CLAP-COUNTRY-CODE          PIC X(2).
           05  CLAP-FILLER          PIC X(17).
