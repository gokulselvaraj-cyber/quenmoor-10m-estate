      * ==================================================================
      * COPYBOOK : JOUC00HE - CARGO JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUC00HE.
           05  JOUC-REC-TYPE        PIC X(2).
           05  JOUC-JOURNAL-NO            PIC X(12).
           05  JOUC-CARGO-REF             PIC X(16).
           05  JOUC-VESSEL-NAME           PIC X(40).
           05  JOUC-TREATY-REF            PIC X(12).
           05  JOUC-CANCELLED-FLAG        PIC X.
           05  JOUC-CARGO-CLASS           PIC X(4).
           05  JOUC-INSURED-NAME          PIC X(60).
           05  JOUC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUC-PORT-OF-DISCHARGE     PIC X(5).
           05  JOUC-FILLER          PIC X(18).
