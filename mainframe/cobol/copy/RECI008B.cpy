      * ==================================================================
      * COPYBOOK : RECI008B - INLAND RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECI008B.
           05  RECI-REC-TYPE        PIC X(2).
           05  RECI-RECONCILIATION-NO     PIC X(12).
           05  RECI-INLAND-REF            PIC X(16).
           05  RECI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECI-CONTACT-EMAIL         PIC X(80).
           05  RECI-STATUS-CODE           PIC X(3).
           05  RECI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECI-LINE-COUNT            PIC S9(9) COMP.
           05  RECI-BROKER-REF            PIC X(14).
           05  RECI-INSURED-NAME          PIC X(60).
           05  RECI-EXPIRY-DATE           PIC 9(8).
           05  RECI-EXPIRY-DATE-R REDEFINES RECI-EXPIRY-DATE.
               10  RECI-YYYY  PIC 9(4).
               10  RECI-MM    PIC 99.
               10  RECI-DD    PIC 99.
           05  RECI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECI-EFFECTIVE-DATE        PIC 9(8).
           05  RECI-EFFECTIVE-DATE-R REDEFINES RECI-EFFECTIVE-DATE.
               10  RECI-YYYY  PIC 9(4).
               10  RECI-MM    PIC 99.
               10  RECI-DD    PIC 99.
           05  RECI-LIEN-FLAG             PIC X.
           05  RECI-FILLER          PIC X(27).
