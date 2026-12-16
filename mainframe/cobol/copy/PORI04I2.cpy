      * ==================================================================
      * COPYBOOK : PORI04I2 - LEVANT INLAND PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORI04I2.
           05  PORI-REC-TYPE        PIC X(2).
           05  PORI-PORT-NO               PIC X(12).
           05  PORI-INLAND-REF            PIC X(10).
           05  PORI-REMARKS               PIC X(120).
           05  PORI-PRIORITY              PIC S9(9) COMP.
           05  PORI-EFFECTIVE-DATE        PIC 9(8).
           05  PORI-EFFECTIVE-DATE-R REDEFINES PORI-EFFECTIVE-DATE.
               10  PORI-YYYY  PIC 9(4).
               10  PORI-MM    PIC 99.
               10  PORI-DD    PIC 99.
           05  PORI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PORI-PORT-OF-LOADING       PIC X(5).
           05  PORI-QUANTITY              PIC S9(9) COMP.
           05  PORI-BROKER-REF            PIC X(14).
           05  PORI-STATUS-CODE           PIC X(3).
           05  PORI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PORI-UPDATED-TS            PIC X(26).
           05  PORI-FILLER          PIC X(18).
