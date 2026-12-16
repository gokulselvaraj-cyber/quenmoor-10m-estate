      * ==================================================================
      * COPYBOOK : ROUP02HC - NORDIC PROJECT ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUP02HC.
           05  ROUP-REC-TYPE        PIC X(2).
           05  ROUP-ROUTE-NO              PIC X(12).
           05  ROUP-PROJECT-REF           PIC X(10).
           05  ROUP-VOYAGE-REF            PIC X(16).
           05  ROUP-INSURED-NAME          PIC X(60).
           05  ROUP-LINE-COUNT            PIC S9(9) COMP.
           05  ROUP-SETTLEMENT-DATE       PIC 9(8).
           05  ROUP-SETTLEMENT-DATE-R REDEFINES ROUP-SETTLEMENT-DATE.
               10  ROUP-YYYY  PIC 9(4).
               10  ROUP-MM    PIC 99.
               10  ROUP-DD    PIC 99.
           05  ROUP-LIEN-FLAG             PIC X.
           05  ROUP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ROUP-STATUS-CODE           PIC X(3).
           05  ROUP-CONTACT-EMAIL         PIC X(80).
           05  ROUP-PORT-OF-DISCHARGE     PIC X(5).
           05  ROUP-FILLER          PIC X(16).
