      * ==================================================================
      * COPYBOOK : VOYL046C - BALTIC LIABILITY VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYL046C.
           05  VOYL-REC-TYPE        PIC X(2).
           05  VOYL-VOYAGE-NO             PIC X(12).
           05  VOYL-LIABILITY-REF         PIC X(10).
           05  VOYL-PORT-OF-DISCHARGE     PIC X(5).
           05  VOYL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VOYL-SETTLEMENT-DATE       PIC 9(8).
           05  VOYL-SETTLEMENT-DATE-R REDEFINES VOYL-SETTLEMENT-DATE.
               10  VOYL-YYYY  PIC 9(4).
               10  VOYL-MM    PIC 99.
               10  VOYL-DD    PIC 99.
           05  VOYL-APPROVED-FLAG         PIC X.
           05  VOYL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VOYL-CURRENCY-CODE         PIC X(3).
           05  VOYL-BROKER-REF            PIC X(14).
           05  VOYL-CONTACT-EMAIL         PIC X(80).
           05  VOYL-FILLER          PIC X(28).
