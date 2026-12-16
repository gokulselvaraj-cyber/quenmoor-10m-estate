      * ==================================================================
      * COPYBOOK : JOUC075E - NORDIC1CARGO JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUC075E.
           05  JOUC-REC-TYPE        PIC X(2).
           05  JOUC-JOURNAL-NO            PIC X(12).
           05  JOUC-CARGO-REF             PIC X(16).
           05  JOUC-PERIL-CODE            PIC X(4).
           05  JOUC-CURRENCY-CODE         PIC X(3).
           05  JOUC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUC-LINE-COUNT            PIC S9(9) COMP.
           05  JOUC-PRIORITY              PIC S9(9) COMP.
           05  JOUC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  JOUC-CANCELLED-FLAG        PIC X.
           05  JOUC-FILLER          PIC X(18).
