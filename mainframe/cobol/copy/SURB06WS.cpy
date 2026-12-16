      * ==================================================================
      * COPYBOOK : SURB06WS - NORDIC1BROKER SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURB06WS.
           05  SURB-REC-TYPE        PIC X(2).
           05  SURB-SURVEYOR-NO           PIC X(12).
           05  SURB-BROKER-REF            PIC X(16).
           05  SURB-EFFECTIVE-DATE        PIC 9(8).
           05  SURB-EFFECTIVE-DATE-R REDEFINES SURB-EFFECTIVE-DATE.
               10  SURB-YYYY  PIC 9(4).
               10  SURB-MM    PIC 99.
               10  SURB-DD    PIC 99.
           05  SURB-CONTACT-EMAIL         PIC X(80).
           05  SURB-CURRENCY-CODE         PIC X(3).
           05  SURB-LINE-COUNT            PIC S9(9) COMP.
           05  SURB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SURB-INSURED-NAME          PIC X(60).
           05  SURB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SURB-EXPIRY-DATE           PIC 9(8).
           05  SURB-EXPIRY-DATE-R REDEFINES SURB-EXPIRY-DATE.
               10  SURB-YYYY  PIC 9(4).
               10  SURB-MM    PIC 99.
               10  SURB-DD    PIC 99.
           05  SURB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SURB-VESSEL-NAME           PIC X(40).
           05  SURB-LIEN-FLAG             PIC X.
           05  SURB-FILLER          PIC X(20).
