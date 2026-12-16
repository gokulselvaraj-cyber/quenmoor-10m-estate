      * ==================================================================
      * COPYBOOK : PERR06QJ - NORDIC1REINSURANCE PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERR06QJ.
           05  PERR-REC-TYPE        PIC X(2).
           05  PERR-PERIL-NO              PIC X(12).
           05  PERR-REINSURANCE-REF       PIC X(12).
           05  PERR-PORT-OF-DISCHARGE     PIC X(5).
           05  PERR-CARGO-CLASS           PIC X(4).
           05  PERR-VOYAGE-REF            PIC X(16).
           05  PERR-COUNTRY-CODE          PIC X(2).
           05  PERR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PERR-SETTLEMENT-DATE       PIC 9(8).
           05  PERR-SETTLEMENT-DATE-R REDEFINES PERR-SETTLEMENT-DATE.
               10  PERR-YYYY  PIC 9(4).
               10  PERR-MM    PIC 99.
               10  PERR-DD    PIC 99.
           05  PERR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERR-CONTACT-EMAIL         PIC X(80).
           05  PERR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PERR-LIEN-FLAG             PIC X.
           05  PERR-LINE-COUNT            PIC S9(9) COMP.
           05  PERR-PORT-OF-LOADING       PIC X(5).
           05  PERR-FILLER          PIC X(35).
