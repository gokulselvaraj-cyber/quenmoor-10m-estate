      * ==================================================================
      * COPYBOOK : TREM01Y8 - AMER MARINE TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREM01Y8.
           05  TREM-REC-TYPE        PIC X(2).
           05  TREM-TREATY-NO             PIC X(12).
           05  TREM-MARINE-REF            PIC X(12).
           05  TREM-VOYAGE-REF            PIC X(16).
           05  TREM-SURVEYOR-REF          PIC X(12).
           05  TREM-CONTACT-EMAIL         PIC X(80).
           05  TREM-EFFECTIVE-DATE        PIC 9(8).
           05  TREM-EFFECTIVE-DATE-R REDEFINES TREM-EFFECTIVE-DATE.
               10  TREM-YYYY  PIC 9(4).
               10  TREM-MM    PIC 99.
               10  TREM-DD    PIC 99.
           05  TREM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TREM-SETTLEMENT-DATE       PIC 9(8).
           05  TREM-SETTLEMENT-DATE-R REDEFINES TREM-SETTLEMENT-DATE.
               10  TREM-YYYY  PIC 9(4).
               10  TREM-MM    PIC 99.
               10  TREM-DD    PIC 99.
           05  TREM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TREM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TREM-COUNTRY-CODE          PIC X(2).
           05  TREM-LINE-COUNT            PIC S9(9) COMP.
           05  TREM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TREM-QUANTITY              PIC S9(9) COMP.
           05  TREM-FILLER          PIC X(24).
