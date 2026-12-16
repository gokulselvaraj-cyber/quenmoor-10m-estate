      * ==================================================================
      * COPYBOOK : ADJB020Q - AMER BROKER ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJB020Q.
           05  ADJB-REC-TYPE        PIC X(2).
           05  ADJB-ADJUSTER-NO           PIC X(12).
           05  ADJB-BROKER-REF            PIC X(10).
           05  ADJB-VESSEL-NAME           PIC X(40).
           05  ADJB-CREATED-BY            PIC X(12).
           05  ADJB-INSURED-NAME          PIC X(60).
           05  ADJB-CURRENCY-CODE         PIC X(3).
           05  ADJB-COUNTRY-CODE          PIC X(2).
           05  ADJB-LIEN-FLAG             PIC X.
           05  ADJB-STATUS-CODE           PIC X(3).
           05  ADJB-REMARKS               PIC X(120).
           05  ADJB-PERIL-CODE            PIC X(4).
           05  ADJB-PORT-OF-DISCHARGE     PIC X(5).
           05  ADJB-LINE-COUNT            PIC S9(9) COMP.
           05  ADJB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ADJB-FILLER          PIC X(18).
