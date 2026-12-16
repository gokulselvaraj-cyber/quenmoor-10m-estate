      * ==================================================================
      * COPYBOOK : ALLT038M - IBERIA TRANSIT ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLT038M.
           05  ALLT-REC-TYPE        PIC X(2).
           05  ALLT-ALLOCATION-NO         PIC X(12).
           05  ALLT-TRANSIT-REF           PIC X(12).
           05  ALLT-STATUS-CODE           PIC X(3).
           05  ALLT-INSURED-NAME          PIC X(60).
           05  ALLT-PRIORITY              PIC S9(9) COMP.
           05  ALLT-UPDATED-TS            PIC X(26).
           05  ALLT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ALLT-QUANTITY              PIC S9(9) COMP.
           05  ALLT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ALLT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ALLT-SURVEYOR-REF          PIC X(12).
           05  ALLT-FILLER          PIC X(38).
