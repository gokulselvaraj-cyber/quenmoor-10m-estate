      * ==================================================================
      * COPYBOOK : LINS0266 - AMER STORAGE LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINS0266.
           05  LINS-REC-TYPE        PIC X(2).
           05  LINS-LINESLIP-NO           PIC X(12).
           05  LINS-STORAGE-REF           PIC X(16).
           05  LINS-TREATY-REF            PIC X(12).
           05  LINS-LINE-COUNT            PIC S9(9) COMP.
           05  LINS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINS-PORT-OF-DISCHARGE     PIC X(5).
           05  LINS-SURVEYOR-REF          PIC X(12).
           05  LINS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINS-CONTACT-EMAIL         PIC X(80).
           05  LINS-EXPIRY-DATE           PIC 9(8).
           05  LINS-EXPIRY-DATE-R REDEFINES LINS-EXPIRY-DATE.
               10  LINS-YYYY  PIC 9(4).
               10  LINS-MM    PIC 99.
               10  LINS-DD    PIC 99.
           05  LINS-VOYAGE-REF            PIC X(16).
           05  LINS-FILLER          PIC X(22).
