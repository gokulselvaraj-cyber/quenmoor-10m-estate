      * ==================================================================
      * COPYBOOK : VOYO012O - EMEA OFFSHORE VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYO012O.
           05  VOYO-REC-TYPE        PIC X(2).
           05  VOYO-VOYAGE-NO             PIC X(12).
           05  VOYO-OFFSHORE-REF          PIC X(12).
           05  VOYO-EFFECTIVE-DATE        PIC 9(8).
           05  VOYO-EFFECTIVE-DATE-R REDEFINES VOYO-EFFECTIVE-DATE.
               10  VOYO-YYYY  PIC 9(4).
               10  VOYO-MM    PIC 99.
               10  VOYO-DD    PIC 99.
           05  VOYO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VOYO-PERIL-CODE            PIC X(4).
           05  VOYO-SURVEYOR-REF          PIC X(12).
           05  VOYO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VOYO-CONTACT-EMAIL         PIC X(80).
           05  VOYO-EXPIRY-DATE           PIC 9(8).
           05  VOYO-EXPIRY-DATE-R REDEFINES VOYO-EXPIRY-DATE.
               10  VOYO-YYYY  PIC 9(4).
               10  VOYO-MM    PIC 99.
               10  VOYO-DD    PIC 99.
           05  VOYO-PRIORITY              PIC S9(9) COMP.
           05  VOYO-FILLER          PIC X(16).
