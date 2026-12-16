      * ==================================================================
      * COPYBOOK : MANF012N - EMEA FLEET MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANF012N.
           05  MANF-REC-TYPE        PIC X(2).
           05  MANF-MANIFEST-NO           PIC X(12).
           05  MANF-FLEET-REF             PIC X(12).
           05  MANF-PRIORITY              PIC S9(9) COMP.
           05  MANF-INSURED-NAME          PIC X(60).
           05  MANF-TREATY-REF            PIC X(12).
           05  MANF-UPDATED-TS            PIC X(26).
           05  MANF-SURVEYOR-REF          PIC X(12).
           05  MANF-EFFECTIVE-DATE        PIC 9(8).
           05  MANF-EFFECTIVE-DATE-R REDEFINES MANF-EFFECTIVE-DATE.
               10  MANF-YYYY  PIC 9(4).
               10  MANF-MM    PIC 99.
               10  MANF-DD    PIC 99.
           05  MANF-CURRENCY-CODE         PIC X(3).
           05  MANF-QUANTITY              PIC S9(9) COMP.
           05  MANF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  MANF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANF-LIEN-FLAG             PIC X.
           05  MANF-FILLER          PIC X(39).
