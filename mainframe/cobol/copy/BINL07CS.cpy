      * ==================================================================
      * COPYBOOK : BINL07CS - IBERIA1LIABILITY BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINL07CS.
           05  BINL-REC-TYPE        PIC X(2).
           05  BINL-BINDER-NO             PIC X(12).
           05  BINL-LIABILITY-REF         PIC X(12).
           05  BINL-PERIL-CODE            PIC X(4).
           05  BINL-CURRENCY-CODE         PIC X(3).
           05  BINL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BINL-LIEN-FLAG             PIC X.
           05  BINL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BINL-CANCELLED-FLAG        PIC X.
           05  BINL-SURVEYOR-REF          PIC X(12).
           05  BINL-LINE-COUNT            PIC S9(9) COMP.
           05  BINL-CREATED-TS            PIC X(26).
           05  BINL-VOYAGE-REF            PIC X(16).
           05  BINL-FILLER          PIC X(20).
