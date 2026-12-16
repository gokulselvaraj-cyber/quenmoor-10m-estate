      * ==================================================================
      * COPYBOOK : RECB04EB - BALTIC BROKER RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECB04EB.
           05  RECB-REC-TYPE        PIC X(2).
           05  RECB-RECONCILIATION-NO     PIC X(12).
           05  RECB-BROKER-REF            PIC X(12).
           05  RECB-SURVEYOR-REF          PIC X(12).
           05  RECB-CONTACT-EMAIL         PIC X(80).
           05  RECB-STATUS-CODE           PIC X(3).
           05  RECB-REMARKS               PIC X(120).
           05  RECB-UPDATED-TS            PIC X(26).
           05  RECB-PORT-OF-DISCHARGE     PIC X(5).
           05  RECB-QUANTITY              PIC S9(9) COMP.
           05  RECB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECB-FILLER          PIC X(27).
