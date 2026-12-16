      * ==================================================================
      * COPYBOOK : PERP075J - NORDIC1PROJECT PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERP075J.
           05  PERP-REC-TYPE        PIC X(2).
           05  PERP-PERIL-NO              PIC X(12).
           05  PERP-PROJECT-REF           PIC X(10).
           05  PERP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERP-PORT-OF-DISCHARGE     PIC X(5).
           05  PERP-INSURED-NAME          PIC X(60).
           05  PERP-REMARKS               PIC X(120).
           05  PERP-STATUS-CODE           PIC X(3).
           05  PERP-PRIORITY              PIC S9(9) COMP.
           05  PERP-COUNTRY-CODE          PIC X(2).
           05  PERP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERP-CANCELLED-FLAG        PIC X.
           05  PERP-LINE-COUNT            PIC S9(9) COMP.
           05  PERP-PERIL-CODE            PIC X(4).
           05  PERP-FILLER          PIC X(23).
