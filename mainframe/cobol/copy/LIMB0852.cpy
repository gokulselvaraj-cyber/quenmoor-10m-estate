      * ==================================================================
      * COPYBOOK : LIMB0852 - GULF1BROKER LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMB0852.
           05  LIMB-REC-TYPE        PIC X(2).
           05  LIMB-LIMIT-NO              PIC X(12).
           05  LIMB-BROKER-REF            PIC X(12).
           05  LIMB-STATUS-CODE           PIC X(3).
           05  LIMB-PERIL-CODE            PIC X(4).
           05  LIMB-REMARKS               PIC X(120).
           05  LIMB-SURVEYOR-REF          PIC X(12).
           05  LIMB-CURRENCY-CODE         PIC X(3).
           05  LIMB-QUANTITY              PIC S9(9) COMP.
           05  LIMB-CREATED-TS            PIC X(26).
           05  LIMB-FILLER          PIC X(30).
