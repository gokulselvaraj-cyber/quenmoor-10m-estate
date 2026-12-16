      * ==================================================================
      * COPYBOOK : JOUS03G2 - GULF STORAGE JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUS03G2.
           05  JOUS-REC-TYPE        PIC X(2).
           05  JOUS-JOURNAL-NO            PIC X(12).
           05  JOUS-STORAGE-REF           PIC X(16).
           05  JOUS-EXPIRY-DATE           PIC 9(8).
           05  JOUS-EXPIRY-DATE-R REDEFINES JOUS-EXPIRY-DATE.
               10  JOUS-YYYY  PIC 9(4).
               10  JOUS-MM    PIC 99.
               10  JOUS-DD    PIC 99.
           05  JOUS-BROKER-REF            PIC X(14).
           05  JOUS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUS-LINE-COUNT            PIC S9(9) COMP.
           05  JOUS-QUANTITY              PIC S9(9) COMP.
           05  JOUS-PERIL-CODE            PIC X(4).
           05  JOUS-APPROVED-FLAG         PIC X.
           05  JOUS-STATUS-CODE           PIC X(3).
           05  JOUS-PRIORITY              PIC S9(9) COMP.
           05  JOUS-COUNTRY-CODE          PIC X(2).
           05  JOUS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  JOUS-FILLER          PIC X(18).
