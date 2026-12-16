      * ==================================================================
      * COPYBOOK : VESS041D - BALTIC STORAGE VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESS041D.
           05  VESS-REC-TYPE        PIC X(2).
           05  VESS-VESSEL-NO             PIC X(12).
           05  VESS-STORAGE-REF           PIC X(12).
           05  VESS-CURRENCY-CODE         PIC X(3).
           05  VESS-VOYAGE-REF            PIC X(16).
           05  VESS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VESS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VESS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESS-EXPIRY-DATE           PIC 9(8).
           05  VESS-EXPIRY-DATE-R REDEFINES VESS-EXPIRY-DATE.
               10  VESS-YYYY  PIC 9(4).
               10  VESS-MM    PIC 99.
               10  VESS-DD    PIC 99.
           05  VESS-VESSEL-NAME           PIC X(40).
           05  VESS-CONTACT-EMAIL         PIC X(80).
           05  VESS-APPROVED-FLAG         PIC X.
           05  VESS-QUANTITY              PIC S9(9) COMP.
           05  VESS-SETTLEMENT-DATE       PIC 9(8).
           05  VESS-SETTLEMENT-DATE-R REDEFINES VESS-SETTLEMENT-DATE.
               10  VESS-YYYY  PIC 9(4).
               10  VESS-MM    PIC 99.
               10  VESS-DD    PIC 99.
           05  VESS-FILLER          PIC X(17).
