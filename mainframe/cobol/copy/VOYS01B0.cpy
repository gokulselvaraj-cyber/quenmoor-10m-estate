      * ==================================================================
      * COPYBOOK : VOYS01B0 - APAC STORAGE VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYS01B0.
           05  VOYS-REC-TYPE        PIC X(2).
           05  VOYS-VOYAGE-NO             PIC X(12).
           05  VOYS-STORAGE-REF           PIC X(12).
           05  VOYS-BROKER-REF            PIC X(14).
           05  VOYS-CURRENCY-CODE         PIC X(3).
           05  VOYS-LINE-COUNT            PIC S9(9) COMP.
           05  VOYS-CONTACT-EMAIL         PIC X(80).
           05  VOYS-EFFECTIVE-DATE        PIC 9(8).
           05  VOYS-EFFECTIVE-DATE-R REDEFINES VOYS-EFFECTIVE-DATE.
               10  VOYS-YYYY  PIC 9(4).
               10  VOYS-MM    PIC 99.
               10  VOYS-DD    PIC 99.
           05  VOYS-VESSEL-NAME           PIC X(40).
           05  VOYS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VOYS-FILLER          PIC X(28).
