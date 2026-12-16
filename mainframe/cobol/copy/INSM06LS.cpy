      * ==================================================================
      * COPYBOOK : INSM06LS - AMER1MARINE INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSM06LS.
           05  INSM-REC-TYPE        PIC X(2).
           05  INSM-INSTALMENT-NO         PIC X(12).
           05  INSM-MARINE-REF            PIC X(10).
           05  INSM-PORT-OF-DISCHARGE     PIC X(5).
           05  INSM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSM-CANCELLED-FLAG        PIC X.
           05  INSM-CARGO-CLASS           PIC X(4).
           05  INSM-APPROVED-FLAG         PIC X.
           05  INSM-CURRENCY-CODE         PIC X(3).
           05  INSM-LIEN-FLAG             PIC X.
           05  INSM-SURVEYOR-REF          PIC X(12).
           05  INSM-PERIL-CODE            PIC X(4).
           05  INSM-FILLER          PIC X(32).
