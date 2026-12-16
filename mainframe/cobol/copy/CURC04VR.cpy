      * ==================================================================
      * COPYBOOK : CURC04VR - LEVANT CARGO CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURC04VR.
           05  CURC-REC-TYPE        PIC X(2).
           05  CURC-CURRENCY-NO           PIC X(12).
           05  CURC-CARGO-REF             PIC X(16).
           05  CURC-CONTACT-EMAIL         PIC X(80).
           05  CURC-VESSEL-NAME           PIC X(40).
           05  CURC-UPDATED-TS            PIC X(26).
           05  CURC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CURC-APPROVED-FLAG         PIC X.
           05  CURC-SURVEYOR-REF          PIC X(12).
           05  CURC-EFFECTIVE-DATE        PIC 9(8).
           05  CURC-EFFECTIVE-DATE-R REDEFINES CURC-EFFECTIVE-DATE.
               10  CURC-YYYY  PIC 9(4).
               10  CURC-MM    PIC 99.
               10  CURC-DD    PIC 99.
           05  CURC-BROKER-REF            PIC X(14).
           05  CURC-FILLER          PIC X(31).
