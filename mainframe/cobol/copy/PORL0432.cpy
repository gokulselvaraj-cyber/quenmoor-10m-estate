      * ==================================================================
      * COPYBOOK : PORL0432 - BALTIC LIABILITY PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORL0432.
           05  PORL-REC-TYPE        PIC X(2).
           05  PORL-PORT-NO               PIC X(12).
           05  PORL-LIABILITY-REF         PIC X(12).
           05  PORL-LIEN-FLAG             PIC X.
           05  PORL-VOYAGE-REF            PIC X(16).
           05  PORL-LINE-COUNT            PIC S9(9) COMP.
           05  PORL-EFFECTIVE-DATE        PIC 9(8).
           05  PORL-EFFECTIVE-DATE-R REDEFINES PORL-EFFECTIVE-DATE.
               10  PORL-YYYY  PIC 9(4).
               10  PORL-MM    PIC 99.
               10  PORL-DD    PIC 99.
           05  PORL-PORT-OF-LOADING       PIC X(5).
           05  PORL-CURRENCY-CODE         PIC X(3).
           05  PORL-PERIL-CODE            PIC X(4).
           05  PORL-APPROVED-FLAG         PIC X.
           05  PORL-CONTACT-EMAIL         PIC X(80).
           05  PORL-FILLER          PIC X(30).
