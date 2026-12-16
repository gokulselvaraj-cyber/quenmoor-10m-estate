      * ==================================================================
      * COPYBOOK : ADJH077E - NORDIC1HULL ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJH077E.
           05  ADJH-REC-TYPE        PIC X(2).
           05  ADJH-ADJUSTER-NO           PIC X(12).
           05  ADJH-HULL-REF              PIC X(16).
           05  ADJH-UPDATED-TS            PIC X(26).
           05  ADJH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ADJH-QUANTITY              PIC S9(9) COMP.
           05  ADJH-PRIORITY              PIC S9(9) COMP.
           05  ADJH-PORT-OF-LOADING       PIC X(5).
           05  ADJH-CREATED-TS            PIC X(26).
           05  ADJH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ADJH-REMARKS               PIC X(120).
           05  ADJH-STATUS-CODE           PIC X(3).
           05  ADJH-TREATY-REF            PIC X(12).
           05  ADJH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJH-FILLER          PIC X(18).
