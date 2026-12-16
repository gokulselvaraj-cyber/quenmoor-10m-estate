      * ==================================================================
      * COPYBOOK : EXCI004P - INLAND EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCI004P.
           05  EXCI-REC-TYPE        PIC X(2).
           05  EXCI-EXCLUSION-NO          PIC X(12).
           05  EXCI-INLAND-REF            PIC X(10).
           05  EXCI-SURVEYOR-REF          PIC X(12).
           05  EXCI-PRIORITY              PIC S9(9) COMP.
           05  EXCI-CURRENCY-CODE         PIC X(3).
           05  EXCI-STATUS-CODE           PIC X(3).
           05  EXCI-INSURED-NAME          PIC X(60).
           05  EXCI-COUNTRY-CODE          PIC X(2).
           05  EXCI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCI-BROKER-REF            PIC X(14).
           05  EXCI-FILLER          PIC X(17).
