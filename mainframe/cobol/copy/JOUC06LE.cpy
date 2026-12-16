      * ==================================================================
      * COPYBOOK : JOUC06LE - AMER1CARGO JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUC06LE.
           05  JOUC-REC-TYPE        PIC X(2).
           05  JOUC-JOURNAL-NO            PIC X(12).
           05  JOUC-CARGO-REF             PIC X(10).
           05  JOUC-BROKER-REF            PIC X(14).
           05  JOUC-UPDATED-TS            PIC X(26).
           05  JOUC-VOYAGE-REF            PIC X(16).
           05  JOUC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  JOUC-INSURED-NAME          PIC X(60).
           05  JOUC-TREATY-REF            PIC X(12).
           05  JOUC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUC-FILLER          PIC X(18).
