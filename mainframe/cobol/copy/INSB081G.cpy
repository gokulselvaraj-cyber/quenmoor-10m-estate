      * ==================================================================
      * COPYBOOK : INSB081G - GULF1BROKER INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSB081G.
           05  INSB-REC-TYPE        PIC X(2).
           05  INSB-INSTALMENT-NO         PIC X(12).
           05  INSB-BROKER-REF            PIC X(16).
           05  INSB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSB-APPROVED-FLAG         PIC X.
           05  INSB-VOYAGE-REF            PIC X(16).
           05  INSB-SETTLEMENT-DATE       PIC 9(8).
           05  INSB-SETTLEMENT-DATE-R REDEFINES INSB-SETTLEMENT-DATE.
               10  INSB-YYYY  PIC 9(4).
               10  INSB-MM    PIC 99.
               10  INSB-DD    PIC 99.
           05  INSB-PERIL-CODE            PIC X(4).
           05  INSB-UPDATED-TS            PIC X(26).
           05  INSB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSB-CANCELLED-FLAG        PIC X.
           05  INSB-PRIORITY              PIC S9(9) COMP.
           05  INSB-LIEN-FLAG             PIC X.
           05  INSB-LINE-COUNT            PIC S9(9) COMP.
           05  INSB-TREATY-REF            PIC X(12).
           05  INSB-FILLER          PIC X(20).
