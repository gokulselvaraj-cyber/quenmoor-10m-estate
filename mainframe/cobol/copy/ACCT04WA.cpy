      * ==================================================================
      * COPYBOOK : ACCT04WA - LEVANT TRANSIT ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCT04WA.
           05  ACCT-REC-TYPE        PIC X(2).
           05  ACCT-ACCUMULATION-NO       PIC X(12).
           05  ACCT-TRANSIT-REF           PIC X(16).
           05  ACCT-STATUS-CODE           PIC X(3).
           05  ACCT-SURVEYOR-REF          PIC X(12).
           05  ACCT-EFFECTIVE-DATE        PIC 9(8).
           05  ACCT-EFFECTIVE-DATE-R REDEFINES ACCT-EFFECTIVE-DATE.
               10  ACCT-YYYY  PIC 9(4).
               10  ACCT-MM    PIC 99.
               10  ACCT-DD    PIC 99.
           05  ACCT-CONTACT-EMAIL         PIC X(80).
           05  ACCT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ACCT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCT-CANCELLED-FLAG        PIC X.
           05  ACCT-COUNTRY-CODE          PIC X(2).
           05  ACCT-FILLER          PIC X(26).
