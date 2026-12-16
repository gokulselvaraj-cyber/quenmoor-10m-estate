      * ==================================================================
      * COPYBOOK : INSH07DM - IBERIA1HULL INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSH07DM.
           05  INSH-REC-TYPE        PIC X(2).
           05  INSH-INSPECTION-NO         PIC X(12).
           05  INSH-HULL-REF              PIC X(12).
           05  INSH-PORT-OF-DISCHARGE     PIC X(5).
           05  INSH-COUNTRY-CODE          PIC X(2).
           05  INSH-CONTACT-EMAIL         PIC X(80).
           05  INSH-CANCELLED-FLAG        PIC X.
           05  INSH-BROKER-REF            PIC X(14).
           05  INSH-UPDATED-TS            PIC X(26).
           05  INSH-EXPIRY-DATE           PIC 9(8).
           05  INSH-EXPIRY-DATE-R REDEFINES INSH-EXPIRY-DATE.
               10  INSH-YYYY  PIC 9(4).
               10  INSH-MM    PIC 99.
               10  INSH-DD    PIC 99.
           05  INSH-PRIORITY              PIC S9(9) COMP.
           05  INSH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSH-CARGO-CLASS           PIC X(4).
           05  INSH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSH-FILLER          PIC X(26).
