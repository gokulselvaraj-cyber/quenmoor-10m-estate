      * ==================================================================
      * COPYBOOK : ADJH013E - EMEA HULL ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJH013E.
           05  ADJH-REC-TYPE        PIC X(2).
           05  ADJH-ADJUSTER-NO           PIC X(12).
           05  ADJH-HULL-REF              PIC X(12).
           05  ADJH-PORT-OF-LOADING       PIC X(5).
           05  ADJH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ADJH-TREATY-REF            PIC X(12).
           05  ADJH-SURVEYOR-REF          PIC X(12).
           05  ADJH-SETTLEMENT-DATE       PIC 9(8).
           05  ADJH-SETTLEMENT-DATE-R REDEFINES ADJH-SETTLEMENT-DATE.
               10  ADJH-YYYY  PIC 9(4).
               10  ADJH-MM    PIC 99.
               10  ADJH-DD    PIC 99.
           05  ADJH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ADJH-QUANTITY              PIC S9(9) COMP.
           05  ADJH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ADJH-PRIORITY              PIC S9(9) COMP.
           05  ADJH-FILLER          PIC X(18).
