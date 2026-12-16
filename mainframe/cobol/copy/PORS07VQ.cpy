      * ==================================================================
      * COPYBOOK : PORS07VQ - GULF1STORAGE PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORS07VQ.
           05  PORS-REC-TYPE        PIC X(2).
           05  PORS-PORT-NO               PIC X(12).
           05  PORS-STORAGE-REF           PIC X(16).
           05  PORS-PORT-OF-LOADING       PIC X(5).
           05  PORS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PORS-TREATY-REF            PIC X(12).
           05  PORS-STATUS-CODE           PIC X(3).
           05  PORS-LIEN-FLAG             PIC X.
           05  PORS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORS-EFFECTIVE-DATE        PIC 9(8).
           05  PORS-EFFECTIVE-DATE-R REDEFINES PORS-EFFECTIVE-DATE.
               10  PORS-YYYY  PIC 9(4).
               10  PORS-MM    PIC 99.
               10  PORS-DD    PIC 99.
           05  PORS-SETTLEMENT-DATE       PIC 9(8).
           05  PORS-SETTLEMENT-DATE-R REDEFINES PORS-SETTLEMENT-DATE.
               10  PORS-YYYY  PIC 9(4).
               10  PORS-MM    PIC 99.
               10  PORS-DD    PIC 99.
           05  PORS-INSURED-NAME          PIC X(60).
           05  PORS-FILLER          PIC X(30).
