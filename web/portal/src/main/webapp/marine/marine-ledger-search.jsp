<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-ledger-search: marine ledger after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Ledger" />
</jsp:include>
<div class="qnm-page qnm-marine-ledger">
  <h1>Marine Ledger</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Ledger no</th>
      <th>Marine ref</th>
      <th>Broker ref</th>
      <th>Gross weight kg</th>
      <th>Deductible amount</th>
      <th>Created by</th>
      <th>Updated ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineLedgerList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.ledgerNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(marineLedger.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${marineLedger.marineRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineLedger.marineRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineLedger.statusCode == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineLedger.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineLedger.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-ledger.deductible-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(marineLedger.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(marineLedger.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${marineLedger.marineRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-ledger.marine-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(marineLedger.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${marineLedger.treatyRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-ledger.treaty-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(marineLedger.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossWeightKg">Gross weight kg</label>
    <input type="text" id="grossWeightKg" name="grossWeightKg" value="${fn:escapeXml(marineLedger.grossWeightKg)}" />
    <span class="hint"><fmt:message key="hint.gross-weight-kg" /></span>
  </div>
  <c:choose>
    <c:when test="${marineLedger.effectiveDate == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineLedger.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineLedger.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-ledger.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${marineLedger.ledgerNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-ledger.ledger-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(marineLedger.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${marineLedger.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-ledger.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${marineLedger.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-ledger.sum-insured.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineLedger.brokerRef == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineLedger.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(marineLedger.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(marineLedger.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${marineLedger.marineRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-ledger.marine-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineLedger.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-ledger.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineLedger.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-ledger.treaty-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineLedger.ledgerNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-ledger.ledger-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineLedger.sumInsured == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineLedger.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineLedger.treatyRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-ledger.treaty-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineLedger.priority == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineLedger.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineLedger.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-ledger.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="ledgerNo">Ledger no</label>
    <input type="text" id="ledgerNo" name="ledgerNo" value="${fn:escapeXml(marineLedger.ledgerNo)}" />
    <span class="hint"><fmt:message key="hint.ledger-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(marineLedger.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(marineLedger.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:choose>
    <c:when test="${marineLedger.priority == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineLedger.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineLedger.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-ledger.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(marineLedger.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${marineLedger.createdBy == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineLedger.createdBy}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
