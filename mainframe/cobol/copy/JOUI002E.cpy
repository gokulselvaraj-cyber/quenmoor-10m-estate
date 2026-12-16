      * ==================================================================
      * COPYBOOK : JOUI002E - INLAND JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUI002E.
           05  JOUI-REC-TYPE        PIC X(2).
           05  JOUI-JOURNAL-NO            PIC X(12).
           05  JOUI-INLAND-REF            PIC X(10).
           05  JOUI-EFFECTIVE-DATE        PIC 9(8).
           05  JOUI-EFFECTIVE-DATE-R REDEFINES JOUI-EFFECTIVE-DATE.
               10  JOUI-YYYY  PIC 9(4).
               10  JOUI-MM    PIC 99.
               10  JOUI-DD    PIC 99.
           05  JOUI-SURVEYOR-REF          PIC X(12).
           05  JOUI-CARGO-CLASS           PIC X(4).
           05  JOUI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUI-EXPIRY-DATE           PIC 9(8).
           05  JOUI-EXPIRY-DATE-R REDEFINES JOUI-EXPIRY-DATE.
               10  JOUI-YYYY  PIC 9(4).
               10  JOUI-MM    PIC 99.
               10  JOUI-DD    PIC 99.
           05  JOUI-LINE-COUNT            PIC S9(9) COMP.
           05  JOUI-LIEN-FLAG             PIC X.
           05  JOUI-CREATED-BY            PIC X(12).
           05  JOUI-BROKER-REF            PIC X(14).
           05  JOUI-CANCELLED-FLAG        PIC X.
           05  JOUI-TREATY-REF            PIC X(12).
           05  JOUI-APPROVED-FLAG         PIC X.
           05  JOUI-FILLER          PIC X(30).
