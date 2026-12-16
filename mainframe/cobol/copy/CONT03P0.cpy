      * ==================================================================
      * COPYBOOK : CONT03P0 - GULF TRANSIT CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONT03P0.
           05  CONT-REC-TYPE        PIC X(2).
           05  CONT-CONDITION-NO          PIC X(12).
           05  CONT-TRANSIT-REF           PIC X(16).
           05  CONT-LIEN-FLAG             PIC X.
           05  CONT-TREATY-REF            PIC X(12).
           05  CONT-BROKER-REF            PIC X(14).
           05  CONT-LINE-COUNT            PIC S9(9) COMP.
           05  CONT-CANCELLED-FLAG        PIC X.
           05  CONT-STATUS-CODE           PIC X(3).
           05  CONT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONT-EXPIRY-DATE           PIC 9(8).
           05  CONT-EXPIRY-DATE-R REDEFINES CONT-EXPIRY-DATE.
               10  CONT-YYYY  PIC 9(4).
               10  CONT-MM    PIC 99.
               10  CONT-DD    PIC 99.
           05  CONT-QUANTITY              PIC S9(9) COMP.
           05  CONT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONT-FILLER          PIC X(28).
