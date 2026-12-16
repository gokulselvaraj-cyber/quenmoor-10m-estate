      * ==================================================================
      * COPYBOOK : VOYS06V0 - NORDIC1STORAGE VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYS06V0.
           05  VOYS-REC-TYPE        PIC X(2).
           05  VOYS-VOYAGE-NO             PIC X(12).
           05  VOYS-STORAGE-REF           PIC X(16).
           05  VOYS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VOYS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VOYS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VOYS-SETTLEMENT-DATE       PIC 9(8).
           05  VOYS-SETTLEMENT-DATE-R REDEFINES VOYS-SETTLEMENT-DATE.
               10  VOYS-YYYY  PIC 9(4).
               10  VOYS-MM    PIC 99.
               10  VOYS-DD    PIC 99.
           05  VOYS-QUANTITY              PIC S9(9) COMP.
           05  VOYS-CURRENCY-CODE         PIC X(3).
           05  VOYS-LIEN-FLAG             PIC X.
           05  VOYS-SURVEYOR-REF          PIC X(12).
           05  VOYS-FILLER          PIC X(28).
