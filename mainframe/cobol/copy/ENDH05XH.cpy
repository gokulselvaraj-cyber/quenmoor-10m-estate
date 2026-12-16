      * ==================================================================
      * COPYBOOK : ENDH05XH - APAC1HULL ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDH05XH.
           05  ENDH-REC-TYPE        PIC X(2).
           05  ENDH-ENDORSEMENT-NO        PIC X(12).
           05  ENDH-HULL-REF              PIC X(16).
           05  ENDH-CONTACT-EMAIL         PIC X(80).
           05  ENDH-STATUS-CODE           PIC X(3).
           05  ENDH-VOYAGE-REF            PIC X(16).
           05  ENDH-REMARKS               PIC X(120).
           05  ENDH-QUANTITY              PIC S9(9) COMP.
           05  ENDH-CREATED-TS            PIC X(26).
           05  ENDH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ENDH-CANCELLED-FLAG        PIC X.
           05  ENDH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ENDH-PRIORITY              PIC S9(9) COMP.
           05  ENDH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDH-BROKER-REF            PIC X(14).
           05  ENDH-FILLER          PIC X(21).
