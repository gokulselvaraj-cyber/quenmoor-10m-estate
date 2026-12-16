      * ==================================================================
      * COPYBOOK : COMT00M6 - EMEA TRANSIT COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMT00M6.
           05  COMT-REC-TYPE        PIC X(2).
           05  COMT-COMMISSION-NO         PIC X(12).
           05  COMT-TRANSIT-REF           PIC X(10).
           05  COMT-CONTACT-EMAIL         PIC X(80).
           05  COMT-UPDATED-TS            PIC X(26).
           05  COMT-STATUS-CODE           PIC X(3).
           05  COMT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COMT-LIEN-FLAG             PIC X.
           05  COMT-CURRENCY-CODE         PIC X(3).
           05  COMT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COMT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COMT-VOYAGE-REF            PIC X(16).
           05  COMT-PORT-OF-DISCHARGE     PIC X(5).
           05  COMT-FILLER          PIC X(22).
