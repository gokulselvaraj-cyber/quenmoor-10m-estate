      * ==================================================================
      * COPYBOOK : VOYB00ZC - EMEA BROKER VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYB00ZC.
           05  VOYB-REC-TYPE        PIC X(2).
           05  VOYB-VOYAGE-NO             PIC X(12).
           05  VOYB-BROKER-REF            PIC X(10).
           05  VOYB-STATUS-CODE           PIC X(3).
           05  VOYB-PORT-OF-LOADING       PIC X(5).
           05  VOYB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYB-COUNTRY-CODE          PIC X(2).
           05  VOYB-CREATED-TS            PIC X(26).
           05  VOYB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VOYB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VOYB-TREATY-REF            PIC X(12).
           05  VOYB-FILLER          PIC X(16).
