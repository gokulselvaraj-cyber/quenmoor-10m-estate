      * ==================================================================
      * COPYBOOK : VOYS0430 - BALTIC STORAGE VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYS0430.
           05  VOYS-REC-TYPE        PIC X(2).
           05  VOYS-VOYAGE-NO             PIC X(12).
           05  VOYS-STORAGE-REF           PIC X(16).
           05  VOYS-INSURED-NAME          PIC X(60).
           05  VOYS-CURRENCY-CODE         PIC X(3).
           05  VOYS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VOYS-APPROVED-FLAG         PIC X.
           05  VOYS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VOYS-EXPIRY-DATE           PIC 9(8).
           05  VOYS-EXPIRY-DATE-R REDEFINES VOYS-EXPIRY-DATE.
               10  VOYS-YYYY  PIC 9(4).
               10  VOYS-MM    PIC 99.
               10  VOYS-DD    PIC 99.
           05  VOYS-PERIL-CODE            PIC X(4).
           05  VOYS-FILLER          PIC X(28).
