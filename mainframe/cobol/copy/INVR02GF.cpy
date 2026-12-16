      * ==================================================================
      * COPYBOOK : INVR02GF - NORDIC REINSURANCE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVR02GF.
           05  INVR-REC-TYPE        PIC X(2).
           05  INVR-INVOICE-NO            PIC X(12).
           05  INVR-REINSURANCE-REF       PIC X(10).
           05  INVR-CREATED-BY            PIC X(12).
           05  INVR-EFFECTIVE-DATE        PIC 9(8).
           05  INVR-EFFECTIVE-DATE-R REDEFINES INVR-EFFECTIVE-DATE.
               10  INVR-YYYY  PIC 9(4).
               10  INVR-MM    PIC 99.
               10  INVR-DD    PIC 99.
           05  INVR-SURVEYOR-REF          PIC X(12).
           05  INVR-CONTACT-EMAIL         PIC X(80).
           05  INVR-TREATY-REF            PIC X(12).
           05  INVR-COUNTRY-CODE          PIC X(2).
           05  INVR-CANCELLED-FLAG        PIC X.
           05  INVR-STATUS-CODE           PIC X(3).
           05  INVR-SETTLEMENT-DATE       PIC 9(8).
           05  INVR-SETTLEMENT-DATE-R REDEFINES INVR-SETTLEMENT-DATE.
               10  INVR-YYYY  PIC 9(4).
               10  INVR-MM    PIC 99.
               10  INVR-DD    PIC 99.
           05  INVR-LINE-COUNT            PIC S9(9) COMP.
           05  INVR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INVR-VESSEL-NAME           PIC X(40).
           05  INVR-FILLER          PIC X(31).
