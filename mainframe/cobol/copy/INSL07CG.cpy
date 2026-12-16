      * ==================================================================
      * COPYBOOK : INSL07CG - IBERIA1LIABILITY INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSL07CG.
           05  INSL-REC-TYPE        PIC X(2).
           05  INSL-INSTALMENT-NO         PIC X(12).
           05  INSL-LIABILITY-REF         PIC X(10).
           05  INSL-REMARKS               PIC X(120).
           05  INSL-COUNTRY-CODE          PIC X(2).
           05  INSL-APPROVED-FLAG         PIC X.
           05  INSL-STATUS-CODE           PIC X(3).
           05  INSL-LINE-COUNT            PIC S9(9) COMP.
           05  INSL-CREATED-TS            PIC X(26).
           05  INSL-UPDATED-TS            PIC X(26).
           05  INSL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSL-CREATED-BY            PIC X(12).
           05  INSL-FILLER          PIC X(32).
