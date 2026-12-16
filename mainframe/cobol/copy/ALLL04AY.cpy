      * ==================================================================
      * COPYBOOK : ALLL04AY - BALTIC LIABILITY ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLL04AY.
           05  ALLL-REC-TYPE        PIC X(2).
           05  ALLL-ALLOCATION-NO         PIC X(12).
           05  ALLL-LIABILITY-REF         PIC X(16).
           05  ALLL-TREATY-REF            PIC X(12).
           05  ALLL-VESSEL-NAME           PIC X(40).
           05  ALLL-PERIL-CODE            PIC X(4).
           05  ALLL-COUNTRY-CODE          PIC X(2).
           05  ALLL-CREATED-TS            PIC X(26).
           05  ALLL-VOYAGE-REF            PIC X(16).
           05  ALLL-UPDATED-TS            PIC X(26).
           05  ALLL-STATUS-CODE           PIC X(3).
           05  ALLL-FILLER          PIC X(26).
