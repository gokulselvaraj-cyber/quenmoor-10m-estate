      * ==================================================================
      * COPYBOOK : EXCT0583 - EMEA1TRANSIT EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCT0583.
           05  EXCT-REC-TYPE        PIC X(2).
           05  EXCT-EXCESS-NO             PIC X(12).
           05  EXCT-TRANSIT-REF           PIC X(12).
           05  EXCT-LIEN-FLAG             PIC X.
           05  EXCT-STATUS-CODE           PIC X(3).
           05  EXCT-SURVEYOR-REF          PIC X(12).
           05  EXCT-SETTLEMENT-DATE       PIC 9(8).
           05  EXCT-SETTLEMENT-DATE-R REDEFINES EXCT-SETTLEMENT-DATE.
               10  EXCT-YYYY  PIC 9(4).
               10  EXCT-MM    PIC 99.
               10  EXCT-DD    PIC 99.
           05  EXCT-CREATED-BY            PIC X(12).
           05  EXCT-INSURED-NAME          PIC X(60).
           05  EXCT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCT-CURRENCY-CODE         PIC X(3).
           05  EXCT-VESSEL-NAME           PIC X(40).
           05  EXCT-TREATY-REF            PIC X(12).
           05  EXCT-PORT-OF-LOADING       PIC X(5).
           05  EXCT-FILLER          PIC X(19).
