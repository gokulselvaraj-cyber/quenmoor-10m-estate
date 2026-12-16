      * ==================================================================
      * COPYBOOK : INSM039S - IBERIA MARINE INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSM039S.
           05  INSM-REC-TYPE        PIC X(2).
           05  INSM-INSTALMENT-NO         PIC X(12).
           05  INSM-MARINE-REF            PIC X(16).
           05  INSM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSM-COUNTRY-CODE          PIC X(2).
           05  INSM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSM-EXPIRY-DATE           PIC 9(8).
           05  INSM-EXPIRY-DATE-R REDEFINES INSM-EXPIRY-DATE.
               10  INSM-YYYY  PIC 9(4).
               10  INSM-MM    PIC 99.
               10  INSM-DD    PIC 99.
           05  INSM-CURRENCY-CODE         PIC X(3).
           05  INSM-VOYAGE-REF            PIC X(16).
           05  INSM-SURVEYOR-REF          PIC X(12).
           05  INSM-BROKER-REF            PIC X(14).
           05  INSM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSM-CONTACT-EMAIL         PIC X(80).
           05  INSM-FILLER          PIC X(32).
