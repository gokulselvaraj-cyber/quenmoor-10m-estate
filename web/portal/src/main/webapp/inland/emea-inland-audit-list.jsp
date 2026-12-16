<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-inland-audit-list: emea inland audit when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Inland Audit" />
</jsp:include>
<div class="qnm-page qnm-emea-inland-audit">
  <h1>Emea Inland Audit</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Audit no</th>
      <th>Inland ref</th>
      <th>Expiry date</th>
      <th>Currency code</th>
      <th>Net amount</th>
      <th>Vessel name</th>
      <th>Lien flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaInlandAuditList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.auditNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(emeaInlandAudit.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="auditNo">Audit no</label>
    <input type="text" id="auditNo" name="auditNo" value="${fn:escapeXml(emeaInlandAudit.auditNo)}" />
    <span class="hint"><fmt:message key="hint.audit-no" /></span>
  </div>
  <c:if test="${emeaInlandAudit.auditNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-inland-audit.audit-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(emeaInlandAudit.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${emeaInlandAudit.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-inland-audit.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaInlandAudit.currencyCode == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandAudit.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaInlandAudit.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-inland-audit.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(emeaInlandAudit.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="auditNo">Audit no</label>
    <input type="text" id="auditNo" name="auditNo" value="${fn:escapeXml(emeaInlandAudit.auditNo)}" />
    <span class="hint"><fmt:message key="hint.audit-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(emeaInlandAudit.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaInlandAudit.lienFlag == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandAudit.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaInlandAudit.currencyCode == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandAudit.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(emeaInlandAudit.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${emeaInlandAudit.auditNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-inland-audit.audit-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaInlandAudit.netAmount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandAudit.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaInlandAudit.expiryDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-inland-audit.expiry-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaInlandAudit.containerCount == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandAudit.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaInlandAudit.vesselName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-inland-audit.vessel-name.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="inlandRef">Inland ref</label>
    <input type="text" id="inlandRef" name="inlandRef" value="${fn:escapeXml(emeaInlandAudit.inlandRef)}" />
    <span class="hint"><fmt:message key="hint.inland-ref" /></span>
  </div>
  <c:if test="${emeaInlandAudit.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-inland-audit.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaInlandAudit.currencyCode == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandAudit.currencyCode}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(emeaInlandAudit.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaInlandAudit.voyageRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandAudit.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaInlandAudit.containerCount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandAudit.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaInlandAudit.countryCode == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandAudit.countryCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaInlandAudit.deductibleAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-inland-audit.deductible-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(emeaInlandAudit.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="deductibleAmount">Deductible amount</label>
    <input type="text" id="deductibleAmount" name="deductibleAmount" value="${fn:escapeXml(emeaInlandAudit.deductibleAmount)}" />
    <span class="hint"><fmt:message key="hint.deductible-amount" /></span>
  </div>
  <c:if test="${emeaInlandAudit.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-inland-audit.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(emeaInlandAudit.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(emeaInlandAudit.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${emeaInlandAudit.expiryDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-inland-audit.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${emeaInlandAudit.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-inland-audit.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaInlandAudit.netAmount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandAudit.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaInlandAudit.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-inland-audit.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaInlandAudit.deductibleAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaInlandAudit.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
