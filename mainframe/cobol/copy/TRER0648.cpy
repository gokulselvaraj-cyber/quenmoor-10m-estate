      * ==================================================================
      * COPYBOOK : TRER0648 - AMER1REINSURANCE TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TRER0648.
           05  TRER-REC-TYPE        PIC X(2).
           05  TRER-TREATY-NO             PIC X(12).
           05  TRER-REINSURANCE-REF       PIC X(16).
           05  TRER-APPROVED-FLAG         PIC X.
           05  TRER-SURVEYOR-REF          PIC X(12).
           05  TRER-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TRER-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TRER-QUANTITY              PIC S9(9) COMP.
           05  TRER-STATUS-CODE           PIC X(3).
           05  TRER-CREATED-TS            PIC X(26).
           05  TRER-PRIORITY              PIC S9(9) COMP.
           05  TRER-SETTLEMENT-DATE       PIC 9(8).
           05  TRER-SETTLEMENT-DATE-R REDEFINES TRER-SETTLEMENT-DATE.
               10  TRER-YYYY  PIC 9(4).
               10  TRER-MM    PIC 99.
               10  TRER-DD    PIC 99.
           05  TRER-PORT-OF-DISCHARGE     PIC X(5).
           05  TRER-FILLER          PIC X(24).
