      * ==================================================================
      * COPYBOOK : HOLL00CN - LIABILITY HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLL00CN.
           05  HOLL-REC-TYPE        PIC X(2).
           05  HOLL-HOLD-NO               PIC X(12).
           05  HOLL-LIABILITY-REF         PIC X(12).
           05  HOLL-LIEN-FLAG             PIC X.
           05  HOLL-PRIORITY              PIC S9(9) COMP.
           05  HOLL-UPDATED-TS            PIC X(26).
           05  HOLL-SURVEYOR-REF          PIC X(12).
           05  HOLL-PORT-OF-LOADING       PIC X(5).
           05  HOLL-STATUS-CODE           PIC X(3).
           05  HOLL-VESSEL-NAME           PIC X(40).
           05  HOLL-FILLER          PIC X(39).
