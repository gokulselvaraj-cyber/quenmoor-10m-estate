      * ==================================================================
      * COPYBOOK : ADJI06QQ - NORDIC1INLAND ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJI06QQ.
           05  ADJI-REC-TYPE        PIC X(2).
           05  ADJI-ADJUSTER-NO           PIC X(12).
           05  ADJI-INLAND-REF            PIC X(16).
           05  ADJI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ADJI-CREATED-BY            PIC X(12).
           05  ADJI-EFFECTIVE-DATE        PIC 9(8).
           05  ADJI-EFFECTIVE-DATE-R REDEFINES ADJI-EFFECTIVE-DATE.
               10  ADJI-YYYY  PIC 9(4).
               10  ADJI-MM    PIC 99.
               10  ADJI-DD    PIC 99.
           05  ADJI-CONTACT-EMAIL         PIC X(80).
           05  ADJI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ADJI-PRIORITY              PIC S9(9) COMP.
           05  ADJI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ADJI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ADJI-QUANTITY              PIC S9(9) COMP.
           05  ADJI-FILLER          PIC X(18).
