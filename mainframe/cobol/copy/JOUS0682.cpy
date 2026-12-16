      * ==================================================================
      * COPYBOOK : JOUS0682 - AMER1STORAGE JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUS0682.
           05  JOUS-REC-TYPE        PIC X(2).
           05  JOUS-JOURNAL-NO            PIC X(12).
           05  JOUS-STORAGE-REF           PIC X(16).
           05  JOUS-SURVEYOR-REF          PIC X(12).
           05  JOUS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  JOUS-LINE-COUNT            PIC S9(9) COMP.
           05  JOUS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  JOUS-CANCELLED-FLAG        PIC X.
           05  JOUS-CREATED-TS            PIC X(26).
           05  JOUS-PORT-OF-LOADING       PIC X(5).
           05  JOUS-TREATY-REF            PIC X(12).
           05  JOUS-CURRENCY-CODE         PIC X(3).
           05  JOUS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  JOUS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUS-FILLER          PIC X(18).
