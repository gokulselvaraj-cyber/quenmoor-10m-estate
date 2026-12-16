      * ==================================================================
      * COPYBOOK : JOUS0042 - STORAGE JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUS0042.
           05  JOUS-REC-TYPE        PIC X(2).
           05  JOUS-JOURNAL-NO            PIC X(12).
           05  JOUS-STORAGE-REF           PIC X(10).
           05  JOUS-SETTLEMENT-DATE       PIC 9(8).
           05  JOUS-SETTLEMENT-DATE-R REDEFINES JOUS-SETTLEMENT-DATE.
               10  JOUS-YYYY  PIC 9(4).
               10  JOUS-MM    PIC 99.
               10  JOUS-DD    PIC 99.
           05  JOUS-APPROVED-FLAG         PIC X.
           05  JOUS-REMARKS               PIC X(120).
           05  JOUS-LIEN-FLAG             PIC X.
           05  JOUS-PORT-OF-LOADING       PIC X(5).
           05  JOUS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  JOUS-CARGO-CLASS           PIC X(4).
           05  JOUS-INSURED-NAME          PIC X(60).
           05  JOUS-STATUS-CODE           PIC X(3).
           05  JOUS-SURVEYOR-REF          PIC X(12).
           05  JOUS-FILLER          PIC X(18).
