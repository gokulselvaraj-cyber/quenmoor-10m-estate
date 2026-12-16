      * ==================================================================
      * COPYBOOK : VOYI04LC - LEVANT INLAND VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYI04LC.
           05  VOYI-REC-TYPE        PIC X(2).
           05  VOYI-VOYAGE-NO             PIC X(12).
           05  VOYI-INLAND-REF            PIC X(16).
           05  VOYI-EXPIRY-DATE           PIC 9(8).
           05  VOYI-EXPIRY-DATE-R REDEFINES VOYI-EXPIRY-DATE.
               10  VOYI-YYYY  PIC 9(4).
               10  VOYI-MM    PIC 99.
               10  VOYI-DD    PIC 99.
           05  VOYI-CONTACT-EMAIL         PIC X(80).
           05  VOYI-VOYAGE-REF            PIC X(16).
           05  VOYI-BROKER-REF            PIC X(14).
           05  VOYI-TREATY-REF            PIC X(12).
           05  VOYI-COUNTRY-CODE          PIC X(2).
           05  VOYI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VOYI-INSURED-NAME          PIC X(60).
           05  VOYI-FILLER          PIC X(16).
