      * ==================================================================
      * COPYBOOK : VOYB03RC - GULF BROKER VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYB03RC.
           05  VOYB-REC-TYPE        PIC X(2).
           05  VOYB-VOYAGE-NO             PIC X(12).
           05  VOYB-BROKER-REF            PIC X(16).
           05  VOYB-PORT-OF-DISCHARGE     PIC X(5).
           05  VOYB-INSURED-NAME          PIC X(60).
           05  VOYB-APPROVED-FLAG         PIC X.
           05  VOYB-SURVEYOR-REF          PIC X(12).
           05  VOYB-PERIL-CODE            PIC X(4).
           05  VOYB-SETTLEMENT-DATE       PIC 9(8).
           05  VOYB-SETTLEMENT-DATE-R REDEFINES VOYB-SETTLEMENT-DATE.
               10  VOYB-YYYY  PIC 9(4).
               10  VOYB-MM    PIC 99.
               10  VOYB-DD    PIC 99.
           05  VOYB-UPDATED-TS            PIC X(26).
           05  VOYB-CONTACT-EMAIL         PIC X(80).
           05  VOYB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VOYB-FILLER          PIC X(16).
