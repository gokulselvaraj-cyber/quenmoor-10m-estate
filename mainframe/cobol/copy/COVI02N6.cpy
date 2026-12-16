      * ==================================================================
      * COPYBOOK : COVI02N6 - NORDIC INLAND COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVI02N6.
           05  COVI-REC-TYPE        PIC X(2).
           05  COVI-COVERAGE-NO           PIC X(12).
           05  COVI-INLAND-REF            PIC X(16).
           05  COVI-APPROVED-FLAG         PIC X.
           05  COVI-SURVEYOR-REF          PIC X(12).
           05  COVI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COVI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVI-LINE-COUNT            PIC S9(9) COMP.
           05  COVI-PRIORITY              PIC S9(9) COMP.
           05  COVI-EFFECTIVE-DATE        PIC 9(8).
           05  COVI-EFFECTIVE-DATE-R REDEFINES COVI-EFFECTIVE-DATE.
               10  COVI-YYYY  PIC 9(4).
               10  COVI-MM    PIC 99.
               10  COVI-DD    PIC 99.
           05  COVI-INSURED-NAME          PIC X(60).
           05  COVI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COVI-LIEN-FLAG             PIC X.
           05  COVI-CONTACT-EMAIL         PIC X(80).
           05  COVI-FILLER          PIC X(34).
