      * ==================================================================
      * COPYBOOK : PORR02IE - NORDIC REINSURANCE PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORR02IE.
           05  PORR-REC-TYPE        PIC X(2).
           05  PORR-PORT-NO               PIC X(12).
           05  PORR-REINSURANCE-REF       PIC X(10).
           05  PORR-TREATY-REF            PIC X(12).
           05  PORR-CONTACT-EMAIL         PIC X(80).
           05  PORR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PORR-VOYAGE-REF            PIC X(16).
           05  PORR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORR-STATUS-CODE           PIC X(3).
           05  PORR-EFFECTIVE-DATE        PIC 9(8).
           05  PORR-EFFECTIVE-DATE-R REDEFINES PORR-EFFECTIVE-DATE.
               10  PORR-YYYY  PIC 9(4).
               10  PORR-MM    PIC 99.
               10  PORR-DD    PIC 99.
           05  PORR-PRIORITY              PIC S9(9) COMP.
           05  PORR-INSURED-NAME          PIC X(60).
           05  PORR-VESSEL-NAME           PIC X(40).
           05  PORR-SURVEYOR-REF          PIC X(12).
           05  PORR-FILLER          PIC X(30).
