      * ==================================================================
      * COPYBOOK : QUOF021E - AMER FLEET QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOF021E.
           05  QUOF-REC-TYPE        PIC X(2).
           05  QUOF-QUOTE-NO              PIC X(12).
           05  QUOF-FLEET-REF             PIC X(12).
           05  QUOF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  QUOF-SETTLEMENT-DATE       PIC 9(8).
           05  QUOF-SETTLEMENT-DATE-R REDEFINES QUOF-SETTLEMENT-DATE.
               10  QUOF-YYYY  PIC 9(4).
               10  QUOF-MM    PIC 99.
               10  QUOF-DD    PIC 99.
           05  QUOF-QUANTITY              PIC S9(9) COMP.
           05  QUOF-UPDATED-TS            PIC X(26).
           05  QUOF-PORT-OF-LOADING       PIC X(5).
           05  QUOF-INSURED-NAME          PIC X(60).
           05  QUOF-CONTACT-EMAIL         PIC X(80).
           05  QUOF-VOYAGE-REF            PIC X(16).
           05  QUOF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  QUOF-CREATED-BY            PIC X(12).
           05  QUOF-STATUS-CODE           PIC X(3).
           05  QUOF-FILLER          PIC X(18).
