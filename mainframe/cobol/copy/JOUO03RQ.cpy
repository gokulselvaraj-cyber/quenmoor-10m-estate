      * ==================================================================
      * COPYBOOK : JOUO03RQ - GULF OFFSHORE JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUO03RQ.
           05  JOUO-REC-TYPE        PIC X(2).
           05  JOUO-JOURNAL-NO            PIC X(12).
           05  JOUO-OFFSHORE-REF          PIC X(16).
           05  JOUO-TREATY-REF            PIC X(12).
           05  JOUO-CURRENCY-CODE         PIC X(3).
           05  JOUO-LIEN-FLAG             PIC X.
           05  JOUO-PRIORITY              PIC S9(9) COMP.
           05  JOUO-LINE-COUNT            PIC S9(9) COMP.
           05  JOUO-SURVEYOR-REF          PIC X(12).
           05  JOUO-CARGO-CLASS           PIC X(4).
           05  JOUO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUO-FILLER          PIC X(30).
