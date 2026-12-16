      * ==================================================================
      * COPYBOOK : INSI05JG - EMEA1INLAND INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSI05JG.
           05  INSI-REC-TYPE        PIC X(2).
           05  INSI-INSTALMENT-NO         PIC X(12).
           05  INSI-INLAND-REF            PIC X(10).
           05  INSI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSI-QUANTITY              PIC S9(9) COMP.
           05  INSI-LINE-COUNT            PIC S9(9) COMP.
           05  INSI-TREATY-REF            PIC X(12).
           05  INSI-INSURED-NAME          PIC X(60).
           05  INSI-CANCELLED-FLAG        PIC X.
           05  INSI-CARGO-CLASS           PIC X(4).
           05  INSI-FILLER          PIC X(20).
