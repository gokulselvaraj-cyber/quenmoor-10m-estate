      * ==================================================================
      * COPYBOOK : RENF00TH - EMEA FLEET RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENF00TH.
           05  RENF-REC-TYPE        PIC X(2).
           05  RENF-RENEWAL-NO            PIC X(12).
           05  RENF-FLEET-REF             PIC X(16).
           05  RENF-VESSEL-NAME           PIC X(40).
           05  RENF-INSURED-NAME          PIC X(60).
           05  RENF-STATUS-CODE           PIC X(3).
           05  RENF-REMARKS               PIC X(120).
           05  RENF-CANCELLED-FLAG        PIC X.
           05  RENF-APPROVED-FLAG         PIC X.
           05  RENF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RENF-CREATED-BY            PIC X(12).
           05  RENF-EFFECTIVE-DATE        PIC 9(8).
           05  RENF-EFFECTIVE-DATE-R REDEFINES RENF-EFFECTIVE-DATE.
               10  RENF-YYYY  PIC 9(4).
               10  RENF-MM    PIC 99.
               10  RENF-DD    PIC 99.
           05  RENF-PORT-OF-DISCHARGE     PIC X(5).
           05  RENF-FILLER          PIC X(21).
