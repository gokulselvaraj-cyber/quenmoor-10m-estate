      * ==================================================================
      * COPYBOOK : BINI02RS - NORDIC INLAND BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINI02RS.
           05  BINI-REC-TYPE        PIC X(2).
           05  BINI-BINDER-NO             PIC X(12).
           05  BINI-INLAND-REF            PIC X(16).
           05  BINI-PORT-OF-DISCHARGE     PIC X(5).
           05  BINI-INSURED-NAME          PIC X(60).
           05  BINI-LIEN-FLAG             PIC X.
           05  BINI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINI-CONTACT-EMAIL         PIC X(80).
           05  BINI-PRIORITY              PIC S9(9) COMP.
           05  BINI-LINE-COUNT            PIC S9(9) COMP.
           05  BINI-FILLER          PIC X(32).
