      * ==================================================================
      * COPYBOOK : INSH01TM - AMER HULL INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSH01TM.
           05  INSH-REC-TYPE        PIC X(2).
           05  INSH-INSPECTION-NO         PIC X(12).
           05  INSH-HULL-REF              PIC X(16).
           05  INSH-CANCELLED-FLAG        PIC X.
           05  INSH-EFFECTIVE-DATE        PIC 9(8).
           05  INSH-EFFECTIVE-DATE-R REDEFINES INSH-EFFECTIVE-DATE.
               10  INSH-YYYY  PIC 9(4).
               10  INSH-MM    PIC 99.
               10  INSH-DD    PIC 99.
           05  INSH-SETTLEMENT-DATE       PIC 9(8).
           05  INSH-SETTLEMENT-DATE-R REDEFINES INSH-SETTLEMENT-DATE.
               10  INSH-YYYY  PIC 9(4).
               10  INSH-MM    PIC 99.
               10  INSH-DD    PIC 99.
           05  INSH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSH-PORT-OF-DISCHARGE     PIC X(5).
           05  INSH-APPROVED-FLAG         PIC X.
           05  INSH-PRIORITY              PIC S9(9) COMP.
           05  INSH-VOYAGE-REF            PIC X(16).
           05  INSH-VESSEL-NAME           PIC X(40).
           05  INSH-CARGO-CLASS           PIC X(4).
           05  INSH-UPDATED-TS            PIC X(26).
           05  INSH-CONTACT-EMAIL         PIC X(80).
           05  INSH-FILLER          PIC X(26).
