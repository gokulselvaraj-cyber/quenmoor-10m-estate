      * ==================================================================
      * COPYBOOK : ENDI01KT - APAC INLAND ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDI01KT.
           05  ENDI-REC-TYPE        PIC X(2).
           05  ENDI-ENDORSEMENT-NO        PIC X(12).
           05  ENDI-INLAND-REF            PIC X(16).
           05  ENDI-LINE-COUNT            PIC S9(9) COMP.
           05  ENDI-REMARKS               PIC X(120).
           05  ENDI-BROKER-REF            PIC X(14).
           05  ENDI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ENDI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ENDI-PRIORITY              PIC S9(9) COMP.
           05  ENDI-VOYAGE-REF            PIC X(16).
           05  ENDI-COUNTRY-CODE          PIC X(2).
           05  ENDI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ENDI-FILLER          PIC X(21).
