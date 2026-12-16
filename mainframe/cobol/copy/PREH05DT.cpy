      * ==================================================================
      * COPYBOOK : PREH05DT - EMEA1HULL PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREH05DT.
           05  PREH-REC-TYPE        PIC X(2).
           05  PREH-PREMIUM-NO            PIC X(12).
           05  PREH-HULL-REF              PIC X(12).
           05  PREH-APPROVED-FLAG         PIC X.
           05  PREH-SURVEYOR-REF          PIC X(12).
           05  PREH-TREATY-REF            PIC X(12).
           05  PREH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREH-INSURED-NAME          PIC X(60).
           05  PREH-SETTLEMENT-DATE       PIC 9(8).
           05  PREH-SETTLEMENT-DATE-R REDEFINES PREH-SETTLEMENT-DATE.
               10  PREH-YYYY  PIC 9(4).
               10  PREH-MM    PIC 99.
               10  PREH-DD    PIC 99.
           05  PREH-CREATED-TS            PIC X(26).
           05  PREH-BROKER-REF            PIC X(14).
           05  PREH-REMARKS               PIC X(120).
           05  PREH-STATUS-CODE           PIC X(3).
           05  PREH-VOYAGE-REF            PIC X(16).
           05  PREH-LIEN-FLAG             PIC X.
           05  PREH-FILLER          PIC X(33).
