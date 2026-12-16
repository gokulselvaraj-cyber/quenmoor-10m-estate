      * ==================================================================
      * COPYBOOK : INSI03VG - GULF INLAND INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSI03VG.
           05  INSI-REC-TYPE        PIC X(2).
           05  INSI-INSTALMENT-NO         PIC X(12).
           05  INSI-INLAND-REF            PIC X(16).
           05  INSI-CARGO-CLASS           PIC X(4).
           05  INSI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSI-CURRENCY-CODE         PIC X(3).
           05  INSI-CREATED-BY            PIC X(12).
           05  INSI-LINE-COUNT            PIC S9(9) COMP.
           05  INSI-CONTACT-EMAIL         PIC X(80).
           05  INSI-QUANTITY              PIC S9(9) COMP.
           05  INSI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSI-TREATY-REF            PIC X(12).
           05  INSI-UPDATED-TS            PIC X(26).
           05  INSI-FILLER          PIC X(20).
