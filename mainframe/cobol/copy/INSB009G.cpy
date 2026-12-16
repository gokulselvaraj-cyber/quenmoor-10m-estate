      * ==================================================================
      * COPYBOOK : INSB009G - BROKER INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSB009G.
           05  INSB-REC-TYPE        PIC X(2).
           05  INSB-INSTALMENT-NO         PIC X(12).
           05  INSB-BROKER-REF            PIC X(12).
           05  INSB-QUANTITY              PIC S9(9) COMP.
           05  INSB-UPDATED-TS            PIC X(26).
           05  INSB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSB-CURRENCY-CODE         PIC X(3).
           05  INSB-CREATED-TS            PIC X(26).
           05  INSB-CREATED-BY            PIC X(12).
           05  INSB-VOYAGE-REF            PIC X(16).
           05  INSB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSB-TREATY-REF            PIC X(12).
           05  INSB-LINE-COUNT            PIC S9(9) COMP.
           05  INSB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSB-FILLER          PIC X(20).
