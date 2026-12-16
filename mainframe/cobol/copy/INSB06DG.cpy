      * ==================================================================
      * COPYBOOK : INSB06DG - AMER1BROKER INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSB06DG.
           05  INSB-REC-TYPE        PIC X(2).
           05  INSB-INSTALMENT-NO         PIC X(12).
           05  INSB-BROKER-REF            PIC X(16).
           05  INSB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSB-PORT-OF-LOADING       PIC X(5).
           05  INSB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSB-PORT-OF-DISCHARGE     PIC X(5).
           05  INSB-EFFECTIVE-DATE        PIC 9(8).
           05  INSB-EFFECTIVE-DATE-R REDEFINES INSB-EFFECTIVE-DATE.
               10  INSB-YYYY  PIC 9(4).
               10  INSB-MM    PIC 99.
               10  INSB-DD    PIC 99.
           05  INSB-VESSEL-NAME           PIC X(40).
           05  INSB-CURRENCY-CODE         PIC X(3).
           05  INSB-EXPIRY-DATE           PIC 9(8).
           05  INSB-EXPIRY-DATE-R REDEFINES INSB-EXPIRY-DATE.
               10  INSB-YYYY  PIC 9(4).
               10  INSB-MM    PIC 99.
               10  INSB-DD    PIC 99.
           05  INSB-CONTACT-EMAIL         PIC X(80).
           05  INSB-CREATED-TS            PIC X(26).
           05  INSB-FILLER          PIC X(20).
