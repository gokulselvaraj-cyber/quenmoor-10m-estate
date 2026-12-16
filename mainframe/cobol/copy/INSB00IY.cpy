      * ==================================================================
      * COPYBOOK : INSB00IY - BROKER INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSB00IY.
           05  INSB-REC-TYPE        PIC X(2).
           05  INSB-INSPECTION-NO         PIC X(12).
           05  INSB-BROKER-REF            PIC X(12).
           05  INSB-INSURED-NAME          PIC X(60).
           05  INSB-QUANTITY              PIC S9(9) COMP.
           05  INSB-CANCELLED-FLAG        PIC X.
           05  INSB-CREATED-TS            PIC X(26).
           05  INSB-COUNTRY-CODE          PIC X(2).
           05  INSB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSB-FILLER          PIC X(26).
