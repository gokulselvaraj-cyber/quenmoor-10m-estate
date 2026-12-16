<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-reconciliation-detail: inland reconciliation before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Reconciliation" />
</jsp:include>
<div class="qnm-page qnm-inland-reconciliation">
  <h1>Inland Reconciliation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Reconciliation no</th>
      <th>Inland ref</th>
      <th>Reserve amount</th>
      <th>Contact email</th>
      <th>Status code</th>
      <th>Net amount</th>
      <th>Line count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandReconciliationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.reconciliationNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.lineCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${inlandReconciliation.inlandRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-reconciliation.inland-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandReconciliation.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-reconciliation.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${inlandReconciliation.reconciliationNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-reconciliation.reconciliation-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(inlandReconciliation.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandReconciliation.brokerRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandReconciliation.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandReconciliation.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-reconciliation.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(inlandReconciliation.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${inlandReconciliation.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-reconciliation.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(inlandReconciliation.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:if test="${inlandReconciliation.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-reconciliation.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandReconciliation.contactEmail == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandReconciliation.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandReconciliation.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-reconciliation.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(inlandReconciliation.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(inlandReconciliation.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandReconciliation.expiryDate == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandReconciliation.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandReconciliation.reserveAmount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandReconciliation.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandReconciliation.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-reconciliation.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${inlandReconciliation.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-reconciliation.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandReconciliation.effectiveDate == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandReconciliation.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandReconciliation.brokerRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandReconciliation.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(inlandReconciliation.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${inlandReconciliation.reserveAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-reconciliation.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandReconciliation.contactEmail gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-reconciliation.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${inlandReconciliation.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-reconciliation.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${inlandReconciliation.grossAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-reconciliation.gross-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandReconciliation.inlandRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandReconciliation.inlandRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandReconciliation.statusCode == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandReconciliation.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandReconciliation.grossAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-reconciliation.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(inlandReconciliation.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandReconciliation.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <c:if test="${inlandReconciliation.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-reconciliation.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(inlandReconciliation.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandReconciliation.insuredName == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandReconciliation.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandReconciliation.grossAmount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandReconciliation.grossAmount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
