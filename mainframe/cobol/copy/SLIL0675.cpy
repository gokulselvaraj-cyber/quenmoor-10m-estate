      * ==================================================================
      * COPYBOOK : SLIL0675 - AMER1LIABILITY SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIL0675.
           05  SLIL-REC-TYPE        PIC X(2).
           05  SLIL-SLIP-NO               PIC X(12).
           05  SLIL-LIABILITY-REF         PIC X(16).
           05  SLIL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SLIL-VOYAGE-REF            PIC X(16).
           05  SLIL-CANCELLED-FLAG        PIC X.
           05  SLIL-TREATY-REF            PIC X(12).
           05  SLIL-SETTLEMENT-DATE       PIC 9(8).
           05  SLIL-SETTLEMENT-DATE-R REDEFINES SLIL-SETTLEMENT-DATE.
               10  SLIL-YYYY  PIC 9(4).
               10  SLIL-MM    PIC 99.
               10  SLIL-DD    PIC 99.
           05  SLIL-PRIORITY              PIC S9(9) COMP.
           05  SLIL-CONTACT-EMAIL         PIC X(80).
           05  SLIL-APPROVED-FLAG         PIC X.
           05  SLIL-STATUS-CODE           PIC X(3).
           05  SLIL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SLIL-QUANTITY              PIC S9(9) COMP.
           05  SLIL-COUNTRY-CODE          PIC X(2).
           05  SLIL-FILLER          PIC X(33).
