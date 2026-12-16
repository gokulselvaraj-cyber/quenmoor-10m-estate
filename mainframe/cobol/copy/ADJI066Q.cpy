      * ==================================================================
      * COPYBOOK : ADJI066Q - AMER1INLAND ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJI066Q.
           05  ADJI-REC-TYPE        PIC X(2).
           05  ADJI-ADJUSTER-NO           PIC X(12).
           05  ADJI-INLAND-REF            PIC X(12).
           05  ADJI-EXPIRY-DATE           PIC 9(8).
           05  ADJI-EXPIRY-DATE-R REDEFINES ADJI-EXPIRY-DATE.
               10  ADJI-YYYY  PIC 9(4).
               10  ADJI-MM    PIC 99.
               10  ADJI-DD    PIC 99.
           05  ADJI-INSURED-NAME          PIC X(60).
           05  ADJI-LINE-COUNT            PIC S9(9) COMP.
           05  ADJI-LIEN-FLAG             PIC X.
           05  ADJI-TREATY-REF            PIC X(12).
           05  ADJI-REMARKS               PIC X(120).
           05  ADJI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ADJI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJI-VOYAGE-REF            PIC X(16).
           05  ADJI-SURVEYOR-REF          PIC X(12).
           05  ADJI-FILLER          PIC X(18).
