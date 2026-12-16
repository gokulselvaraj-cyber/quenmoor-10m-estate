      * ==================================================================
      * COPYBOOK : LINS00I6 - STORAGE LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINS00I6.
           05  LINS-REC-TYPE        PIC X(2).
           05  LINS-LINESLIP-NO           PIC X(12).
           05  LINS-STORAGE-REF           PIC X(12).
           05  LINS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINS-CREATED-TS            PIC X(26).
           05  LINS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LINS-LINE-COUNT            PIC S9(9) COMP.
           05  LINS-BROKER-REF            PIC X(14).
           05  LINS-PRIORITY              PIC S9(9) COMP.
           05  LINS-PORT-OF-LOADING       PIC X(5).
           05  LINS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINS-UPDATED-TS            PIC X(26).
           05  LINS-FILLER          PIC X(22).
