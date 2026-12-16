<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-audit-list: inland audit when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Audit" />
</jsp:include>
<div class="qnm-page qnm-inland-audit">
  <h1>Inland Audit</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Audit no</th>
      <th>Inland ref</th>
      <th>Tax amount</th>
      <th>Country code</th>
      <th>Line count</th>
      <th>Quantity</th>
      <th>Effective date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandAuditList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.auditNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${inlandAudit.portOfDischarge == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandAudit.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandAudit.grossAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-audit.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(inlandAudit.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(inlandAudit.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandAudit.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(inlandAudit.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <div class="qnm-field">
    <label for="auditNo">Audit no</label>
    <input type="text" id="auditNo" name="auditNo" value="${fn:escapeXml(inlandAudit.auditNo)}" />
    <span class="hint"><fmt:message key="hint.audit-no" /></span>
  </div>
  <c:if test="${inlandAudit.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-audit.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${inlandAudit.createdTs gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-audit.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${inlandAudit.portOfDischarge gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-audit.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandAudit.countryCode == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandAudit.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${inlandAudit.reserveAmount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandAudit.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(inlandAudit.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <c:if test="${inlandAudit.auditNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-audit.audit-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(inlandAudit.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(inlandAudit.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(inlandAudit.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(inlandAudit.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(inlandAudit.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${inlandAudit.auditNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-audit.audit-no.notice" />
    </div>
  </c:if>
  <c:if test="${inlandAudit.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-audit.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandAudit.reserveAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandAudit.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandAudit.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-audit.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${inlandAudit.quantity gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-audit.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${inlandAudit.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-audit.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandAudit.createdTs == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandAudit.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(inlandAudit.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${inlandAudit.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-audit.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="auditNo">Audit no</label>
    <input type="text" id="auditNo" name="auditNo" value="${fn:escapeXml(inlandAudit.auditNo)}" />
    <span class="hint"><fmt:message key="hint.audit-no" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
