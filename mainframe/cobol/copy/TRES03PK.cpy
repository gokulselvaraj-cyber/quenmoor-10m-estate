      * ==================================================================
      * COPYBOOK : TRES03PK - GULF STORAGE TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TRES03PK.
           05  TRES-REC-TYPE        PIC X(2).
           05  TRES-TREATY-NO             PIC X(12).
           05  TRES-STORAGE-REF           PIC X(12).
           05  TRES-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TRES-SETTLEMENT-DATE       PIC 9(8).
           05  TRES-SETTLEMENT-DATE-R REDEFINES TRES-SETTLEMENT-DATE.
               10  TRES-YYYY  PIC 9(4).
               10  TRES-MM    PIC 99.
               10  TRES-DD    PIC 99.
           05  TRES-UPDATED-TS            PIC X(26).
           05  TRES-PORT-OF-LOADING       PIC X(5).
           05  TRES-TREATY-REF            PIC X(12).
           05  TRES-BROKER-REF            PIC X(14).
           05  TRES-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TRES-CURRENCY-CODE         PIC X(3).
           05  TRES-FILLER          PIC X(24).
