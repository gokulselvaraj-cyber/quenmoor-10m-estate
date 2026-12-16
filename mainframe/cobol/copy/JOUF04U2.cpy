      * ==================================================================
      * COPYBOOK : JOUF04U2 - LEVANT FLEET JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUF04U2.
           05  JOUF-REC-TYPE        PIC X(2).
           05  JOUF-JOURNAL-NO            PIC X(12).
           05  JOUF-FLEET-REF             PIC X(16).
           05  JOUF-COUNTRY-CODE          PIC X(2).
           05  JOUF-EXPIRY-DATE           PIC 9(8).
           05  JOUF-EXPIRY-DATE-R REDEFINES JOUF-EXPIRY-DATE.
               10  JOUF-YYYY  PIC 9(4).
               10  JOUF-MM    PIC 99.
               10  JOUF-DD    PIC 99.
           05  JOUF-REMARKS               PIC X(120).
           05  JOUF-PRIORITY              PIC S9(9) COMP.
           05  JOUF-CANCELLED-FLAG        PIC X.
           05  JOUF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUF-CONTACT-EMAIL         PIC X(80).
           05  JOUF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  JOUF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUF-FILLER          PIC X(18).
