      * ==================================================================
      * COPYBOOK : JOUC03TE - GULF CARGO JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUC03TE.
           05  JOUC-REC-TYPE        PIC X(2).
           05  JOUC-JOURNAL-NO            PIC X(12).
           05  JOUC-CARGO-REF             PIC X(10).
           05  JOUC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  JOUC-LIEN-FLAG             PIC X.
           05  JOUC-PORT-OF-LOADING       PIC X(5).
           05  JOUC-CONTACT-EMAIL         PIC X(80).
           05  JOUC-LINE-COUNT            PIC S9(9) COMP.
           05  JOUC-TREATY-REF            PIC X(12).
           05  JOUC-FILLER          PIC X(18).
