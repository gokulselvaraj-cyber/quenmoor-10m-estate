      * ==================================================================
      * COPYBOOK : CLAB02LD - NORDIC BROKER CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAB02LD.
           05  CLAB-REC-TYPE        PIC X(2).
           05  CLAB-CLAIM-NO              PIC X(12).
           05  CLAB-BROKER-REF            PIC X(12).
           05  CLAB-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAB-EXPIRY-DATE           PIC 9(8).
           05  CLAB-EXPIRY-DATE-R REDEFINES CLAB-EXPIRY-DATE.
               10  CLAB-YYYY  PIC 9(4).
               10  CLAB-MM    PIC 99.
               10  CLAB-DD    PIC 99.
           05  CLAB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAB-QUANTITY              PIC S9(9) COMP.
           05  CLAB-TREATY-REF            PIC X(12).
           05  CLAB-EFFECTIVE-DATE        PIC 9(8).
           05  CLAB-EFFECTIVE-DATE-R REDEFINES CLAB-EFFECTIVE-DATE.
               10  CLAB-YYYY  PIC 9(4).
               10  CLAB-MM    PIC 99.
               10  CLAB-DD    PIC 99.
           05  CLAB-LINE-COUNT            PIC S9(9) COMP.
           05  CLAB-STATUS-CODE           PIC X(3).
           05  CLAB-SURVEYOR-REF          PIC X(12).
           05  CLAB-SETTLEMENT-DATE       PIC 9(8).
           05  CLAB-SETTLEMENT-DATE-R REDEFINES CLAB-SETTLEMENT-DATE.
               10  CLAB-YYYY  PIC 9(4).
               10  CLAB-MM    PIC 99.
               10  CLAB-DD    PIC 99.
           05  CLAB-CANCELLED-FLAG        PIC X.
           05  CLAB-FILLER          PIC X(17).
