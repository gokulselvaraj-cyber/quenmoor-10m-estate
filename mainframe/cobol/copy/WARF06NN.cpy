      * ==================================================================
      * COPYBOOK : WARF06NN - AMER1FLEET WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARF06NN.
           05  WARF-REC-TYPE        PIC X(2).
           05  WARF-WARRANTY-NO           PIC X(12).
           05  WARF-FLEET-REF             PIC X(16).
           05  WARF-VESSEL-NAME           PIC X(40).
           05  WARF-VOYAGE-REF            PIC X(16).
           05  WARF-EXPIRY-DATE           PIC 9(8).
           05  WARF-EXPIRY-DATE-R REDEFINES WARF-EXPIRY-DATE.
               10  WARF-YYYY  PIC 9(4).
               10  WARF-MM    PIC 99.
               10  WARF-DD    PIC 99.
           05  WARF-PERIL-CODE            PIC X(4).
           05  WARF-REMARKS               PIC X(120).
           05  WARF-STATUS-CODE           PIC X(3).
           05  WARF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  WARF-FILLER          PIC X(27).
