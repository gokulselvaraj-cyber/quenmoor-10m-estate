      * ==================================================================
      * COPYBOOK : CONM05OO - APAC1MARINE CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONM05OO.
           05  CONM-REC-TYPE        PIC X(2).
           05  CONM-CONDITION-NO          PIC X(12).
           05  CONM-MARINE-REF            PIC X(10).
           05  CONM-UPDATED-TS            PIC X(26).
           05  CONM-CREATED-TS            PIC X(26).
           05  CONM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONM-SURVEYOR-REF          PIC X(12).
           05  CONM-COUNTRY-CODE          PIC X(2).
           05  CONM-LIEN-FLAG             PIC X.
           05  CONM-LINE-COUNT            PIC S9(9) COMP.
           05  CONM-STATUS-CODE           PIC X(3).
           05  CONM-PRIORITY              PIC S9(9) COMP.
           05  CONM-INSURED-NAME          PIC X(60).
           05  CONM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONM-FILLER          PIC X(16).
