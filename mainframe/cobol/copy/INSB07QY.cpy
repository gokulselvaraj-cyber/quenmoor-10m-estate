      * ==================================================================
      * COPYBOOK : INSB07QY - IBERIA1BROKER INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSB07QY.
           05  INSB-REC-TYPE        PIC X(2).
           05  INSB-INSPECTION-NO         PIC X(12).
           05  INSB-BROKER-REF            PIC X(10).
           05  INSB-QUANTITY              PIC S9(9) COMP.
           05  INSB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSB-LINE-COUNT            PIC S9(9) COMP.
           05  INSB-UPDATED-TS            PIC X(26).
           05  INSB-PORT-OF-LOADING       PIC X(5).
           05  INSB-EFFECTIVE-DATE        PIC 9(8).
           05  INSB-EFFECTIVE-DATE-R REDEFINES INSB-EFFECTIVE-DATE.
               10  INSB-YYYY  PIC 9(4).
               10  INSB-MM    PIC 99.
               10  INSB-DD    PIC 99.
           05  INSB-CREATED-BY            PIC X(12).
           05  INSB-PORT-OF-DISCHARGE     PIC X(5).
           05  INSB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSB-SURVEYOR-REF          PIC X(12).
           05  INSB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSB-PRIORITY              PIC S9(9) COMP.
           05  INSB-FILLER          PIC X(26).
