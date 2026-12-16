      * ==================================================================
      * COPYBOOK : BINL00OS - EMEA LIABILITY BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINL00OS.
           05  BINL-REC-TYPE        PIC X(2).
           05  BINL-BINDER-NO             PIC X(12).
           05  BINL-LIABILITY-REF         PIC X(16).
           05  BINL-UPDATED-TS            PIC X(26).
           05  BINL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BINL-PORT-OF-LOADING       PIC X(5).
           05  BINL-BROKER-REF            PIC X(14).
           05  BINL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BINL-LIEN-FLAG             PIC X.
           05  BINL-PORT-OF-DISCHARGE     PIC X(5).
           05  BINL-CANCELLED-FLAG        PIC X.
           05  BINL-VOYAGE-REF            PIC X(16).
           05  BINL-FILLER          PIC X(20).
