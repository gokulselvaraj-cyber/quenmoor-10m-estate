      * ==================================================================
      * COPYBOOK : PERM084J - GULF1MARINE PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERM084J.
           05  PERM-REC-TYPE        PIC X(2).
           05  PERM-PERIL-NO              PIC X(12).
           05  PERM-MARINE-REF            PIC X(10).
           05  PERM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PERM-CONTACT-EMAIL         PIC X(80).
           05  PERM-INSURED-NAME          PIC X(60).
           05  PERM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PERM-EXPIRY-DATE           PIC 9(8).
           05  PERM-EXPIRY-DATE-R REDEFINES PERM-EXPIRY-DATE.
               10  PERM-YYYY  PIC 9(4).
               10  PERM-MM    PIC 99.
               10  PERM-DD    PIC 99.
           05  PERM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PERM-PORT-OF-LOADING       PIC X(5).
           05  PERM-UPDATED-TS            PIC X(26).
           05  PERM-COUNTRY-CODE          PIC X(2).
           05  PERM-LIEN-FLAG             PIC X.
           05  PERM-SURVEYOR-REF          PIC X(12).
           05  PERM-REMARKS               PIC X(120).
           05  PERM-FILLER          PIC X(35).
