      * ==================================================================
      * COPYBOOK : ALLL036Y - IBERIA LIABILITY ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLL036Y.
           05  ALLL-REC-TYPE        PIC X(2).
           05  ALLL-ALLOCATION-NO         PIC X(12).
           05  ALLL-LIABILITY-REF         PIC X(10).
           05  ALLL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLL-APPROVED-FLAG         PIC X.
           05  ALLL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLL-CONTACT-EMAIL         PIC X(80).
           05  ALLL-LINE-COUNT            PIC S9(9) COMP.
           05  ALLL-COUNTRY-CODE          PIC X(2).
           05  ALLL-UPDATED-TS            PIC X(26).
           05  ALLL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ALLL-FILLER          PIC X(26).
