      * ==================================================================
      * COPYBOOK : CERM02XN - IBERIA MARINE CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERM02XN.
           05  CERM-REC-TYPE        PIC X(2).
           05  CERM-CERTIFICATE-NO        PIC X(12).
           05  CERM-MARINE-REF            PIC X(16).
           05  CERM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CERM-PORT-OF-LOADING       PIC X(5).
           05  CERM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CERM-CURRENCY-CODE         PIC X(3).
           05  CERM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CERM-QUANTITY              PIC S9(9) COMP.
           05  CERM-BROKER-REF            PIC X(14).
           05  CERM-EFFECTIVE-DATE        PIC 9(8).
           05  CERM-EFFECTIVE-DATE-R REDEFINES CERM-EFFECTIVE-DATE.
               10  CERM-YYYY  PIC 9(4).
               10  CERM-MM    PIC 99.
               10  CERM-DD    PIC 99.
           05  CERM-CONTACT-EMAIL         PIC X(80).
           05  CERM-VESSEL-NAME           PIC X(40).
           05  CERM-REMARKS               PIC X(120).
           05  CERM-FILLER          PIC X(27).
