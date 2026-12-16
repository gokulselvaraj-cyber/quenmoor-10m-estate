      * ==================================================================
      * COPYBOOK : QUOS00NE - EMEA STORAGE QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOS00NE.
           05  QUOS-REC-TYPE        PIC X(2).
           05  QUOS-QUOTE-NO              PIC X(12).
           05  QUOS-STORAGE-REF           PIC X(12).
           05  QUOS-LINE-COUNT            PIC S9(9) COMP.
           05  QUOS-PORT-OF-DISCHARGE     PIC X(5).
           05  QUOS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  QUOS-STATUS-CODE           PIC X(3).
           05  QUOS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  QUOS-COUNTRY-CODE          PIC X(2).
           05  QUOS-TREATY-REF            PIC X(12).
           05  QUOS-CARGO-CLASS           PIC X(4).
           05  QUOS-FILLER          PIC X(18).
