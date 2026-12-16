      * ==================================================================
      * COPYBOOK : PERP03TJ - GULF PROJECT PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERP03TJ.
           05  PERP-REC-TYPE        PIC X(2).
           05  PERP-PERIL-NO              PIC X(12).
           05  PERP-PROJECT-REF           PIC X(12).
           05  PERP-UPDATED-TS            PIC X(26).
           05  PERP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERP-SURVEYOR-REF          PIC X(12).
           05  PERP-BROKER-REF            PIC X(14).
           05  PERP-CREATED-BY            PIC X(12).
           05  PERP-PORT-OF-LOADING       PIC X(5).
           05  PERP-LINE-COUNT            PIC S9(9) COMP.
           05  PERP-CONTACT-EMAIL         PIC X(80).
           05  PERP-EFFECTIVE-DATE        PIC 9(8).
           05  PERP-EFFECTIVE-DATE-R REDEFINES PERP-EFFECTIVE-DATE.
               10  PERP-YYYY  PIC 9(4).
               10  PERP-MM    PIC 99.
               10  PERP-DD    PIC 99.
           05  PERP-CURRENCY-CODE         PIC X(3).
           05  PERP-PERIL-CODE            PIC X(4).
           05  PERP-PRIORITY              PIC S9(9) COMP.
           05  PERP-FILLER          PIC X(23).
