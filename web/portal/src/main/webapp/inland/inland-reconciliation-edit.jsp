<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-reconciliation-edit: inland reconciliation after the broker amends the slip --%>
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
  <c:if test="${inlandReconciliation.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-reconciliation.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandReconciliation.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-reconciliation.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(inlandReconciliation.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(inlandReconciliation.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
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
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(inlandReconciliation.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandReconciliation.insuredName == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandReconciliation.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandReconciliation.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-reconciliation.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(inlandReconciliation.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandReconciliation.lineCount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandReconciliation.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandReconciliation.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-reconciliation.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandReconciliation.insuredName == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandReconciliation.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(inlandReconciliation.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${inlandReconciliation.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-reconciliation.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandReconciliation.brokerRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandReconciliation.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandReconciliation.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-reconciliation.reserve-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandReconciliation.netAmount == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandReconciliation.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandReconciliation.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <c:if test="${inlandReconciliation.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-reconciliation.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandReconciliation.reserveAmount == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandReconciliation.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(inlandReconciliation.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(inlandReconciliation.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:if test="${inlandReconciliation.reconciliationNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-reconciliation.reconciliation-no.notice" />
    </div>
  </c:if>
  <c:if test="${inlandReconciliation.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-reconciliation.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${inlandReconciliation.contactEmail gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-reconciliation.contact-email.notice" />
    </div>
  </c:if>
  <c:if test="${inlandReconciliation.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-reconciliation.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandReconciliation.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-reconciliation.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandReconciliation.brokerRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandReconciliation.brokerRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(inlandReconciliation.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <c:if test="${inlandReconciliation.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-reconciliation.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandReconciliation.effectiveDate == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandReconciliation.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandReconciliation.reserveAmount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandReconciliation.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandReconciliation.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-reconciliation.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(inlandReconciliation.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:if test="${inlandReconciliation.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-reconciliation.insured-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(inlandReconciliation.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(inlandReconciliation.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandReconciliation.lienFlag == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandReconciliation.lienFlag}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
