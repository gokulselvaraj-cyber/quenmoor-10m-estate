      * ==================================================================
      * COPYBOOK : BINL01SS - AMER LIABILITY BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINL01SS.
           05  BINL-REC-TYPE        PIC X(2).
           05  BINL-BINDER-NO             PIC X(12).
           05  BINL-LIABILITY-REF         PIC X(12).
           05  BINL-CREATED-BY            PIC X(12).
           05  BINL-INSURED-NAME          PIC X(60).
           05  BINL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINL-TREATY-REF            PIC X(12).
           05  BINL-CONTACT-EMAIL         PIC X(80).
           05  BINL-STATUS-CODE           PIC X(3).
           05  BINL-QUANTITY              PIC S9(9) COMP.
           05  BINL-EXPIRY-DATE           PIC 9(8).
           05  BINL-EXPIRY-DATE-R REDEFINES BINL-EXPIRY-DATE.
               10  BINL-YYYY  PIC 9(4).
               10  BINL-MM    PIC 99.
               10  BINL-DD    PIC 99.
           05  BINL-FILLER          PIC X(20).
