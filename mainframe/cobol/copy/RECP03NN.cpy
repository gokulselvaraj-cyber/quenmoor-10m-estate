      * ==================================================================
      * COPYBOOK : RECP03NN - GULF PROJECT RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECP03NN.
           05  RECP-REC-TYPE        PIC X(2).
           05  RECP-RECONCILIATION-NO     PIC X(12).
           05  RECP-PROJECT-REF           PIC X(16).
           05  RECP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECP-COUNTRY-CODE          PIC X(2).
           05  RECP-CREATED-BY            PIC X(12).
           05  RECP-PRIORITY              PIC S9(9) COMP.
           05  RECP-QUANTITY              PIC S9(9) COMP.
           05  RECP-PORT-OF-LOADING       PIC X(5).
           05  RECP-LINE-COUNT            PIC S9(9) COMP.
           05  RECP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECP-FILLER          PIC X(27).
