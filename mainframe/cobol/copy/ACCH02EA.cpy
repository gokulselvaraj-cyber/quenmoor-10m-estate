      * ==================================================================
      * COPYBOOK : ACCH02EA - NORDIC HULL ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCH02EA.
           05  ACCH-REC-TYPE        PIC X(2).
           05  ACCH-ACCUMULATION-NO       PIC X(12).
           05  ACCH-HULL-REF              PIC X(12).
           05  ACCH-BROKER-REF            PIC X(14).
           05  ACCH-EFFECTIVE-DATE        PIC 9(8).
           05  ACCH-EFFECTIVE-DATE-R REDEFINES ACCH-EFFECTIVE-DATE.
               10  ACCH-YYYY  PIC 9(4).
               10  ACCH-MM    PIC 99.
               10  ACCH-DD    PIC 99.
           05  ACCH-LIEN-FLAG             PIC X.
           05  ACCH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ACCH-SURVEYOR-REF          PIC X(12).
           05  ACCH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCH-CONTACT-EMAIL         PIC X(80).
           05  ACCH-LINE-COUNT            PIC S9(9) COMP.
           05  ACCH-FILLER          PIC X(26).
