      * ==================================================================
      * COPYBOOK : JOUS02C2 - NORDIC STORAGE JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUS02C2.
           05  JOUS-REC-TYPE        PIC X(2).
           05  JOUS-JOURNAL-NO            PIC X(12).
           05  JOUS-STORAGE-REF           PIC X(12).
           05  JOUS-LIEN-FLAG             PIC X.
           05  JOUS-SURVEYOR-REF          PIC X(12).
           05  JOUS-LINE-COUNT            PIC S9(9) COMP.
           05  JOUS-TREATY-REF            PIC X(12).
           05  JOUS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  JOUS-EXPIRY-DATE           PIC 9(8).
           05  JOUS-EXPIRY-DATE-R REDEFINES JOUS-EXPIRY-DATE.
               10  JOUS-YYYY  PIC 9(4).
               10  JOUS-MM    PIC 99.
               10  JOUS-DD    PIC 99.
           05  JOUS-APPROVED-FLAG         PIC X.
           05  JOUS-EFFECTIVE-DATE        PIC 9(8).
           05  JOUS-EFFECTIVE-DATE-R REDEFINES JOUS-EFFECTIVE-DATE.
               10  JOUS-YYYY  PIC 9(4).
               10  JOUS-MM    PIC 99.
               10  JOUS-DD    PIC 99.
           05  JOUS-FILLER          PIC X(18).
