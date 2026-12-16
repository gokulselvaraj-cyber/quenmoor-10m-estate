<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- transit-ledger-search: transit ledger when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Transit Ledger" />
</jsp:include>
<div class="qnm-page qnm-transit-ledger">
  <h1>Transit Ledger</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Ledger no</th>
      <th>Transit ref</th>
      <th>Broker ref</th>
      <th>Remarks</th>
      <th>Port of discharge</th>
      <th>Sum insured</th>
      <th>Created by</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${transitLedgerList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.ledgerNo}" /></td>
          <td><c:out value="${row.transitRef}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.createdBy}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${transitLedger.containerCount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitLedger.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(transitLedger.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(transitLedger.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${transitLedger.priority gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-ledger.priority.notice" />
    </div>
  </c:if>
  <c:if test="${transitLedger.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-ledger.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${transitLedger.transitRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-ledger.transit-ref.notice" />
    </div>
  </c:if>
  <c:if test="${transitLedger.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-ledger.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(transitLedger.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:choose>
    <c:when test="${transitLedger.ledgerNo == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitLedger.ledgerNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitLedger.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-ledger.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(transitLedger.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${transitLedger.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-ledger.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${transitLedger.ledgerNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-ledger.ledger-no.notice" />
    </div>
  </c:if>
  <c:if test="${transitLedger.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="transit-ledger.deductible-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(transitLedger.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:choose>
    <c:when test="${transitLedger.createdBy == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitLedger.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${transitLedger.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="transit-ledger.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${transitLedger.remarks == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitLedger.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${transitLedger.remarks == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${transitLedger.remarks}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(transitLedger.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(transitLedger.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${transitLedger.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-ledger.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ledgerNo">Ledger no</label>
    <input type="text" id="ledgerNo" name="ledgerNo" value="${fn:escapeXml(transitLedger.ledgerNo)}" />
    <span class="hint"><fmt:message key="hint.ledger-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitLedger.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <c:if test="${transitLedger.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-ledger.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${transitLedger.priority gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-ledger.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(transitLedger.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="transitRef">Transit ref</label>
    <input type="text" id="transitRef" name="transitRef" value="${fn:escapeXml(transitLedger.transitRef)}" />
    <span class="hint"><fmt:message key="hint.transit-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(transitLedger.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${transitLedger.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-ledger.effective-date.notice" />
    </div>
  </c:if>
  <c:if test="${transitLedger.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-ledger.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(transitLedger.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${transitLedger.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="transit-ledger.broker-ref.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
