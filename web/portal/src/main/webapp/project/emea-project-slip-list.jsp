<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-project-slip-list: emea project slip ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Project Slip" />
</jsp:include>
<div class="qnm-page qnm-emea-project-slip">
  <h1>Emea Project Slip</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Slip no</th>
      <th>Project ref</th>
      <th>Currency code</th>
      <th>Quantity</th>
      <th>Port of loading</th>
      <th>Created by</th>
      <th>Line count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaProjectSlipList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.slipNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><c:out value="${row.quantity}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(emeaProjectSlip.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <c:if test="${emeaProjectSlip.insuredName gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-slip.insured-name.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectSlip.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-slip.currency-code.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectSlip.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-slip.currency-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaProjectSlip.effectiveDate == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectSlip.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="slipNo">Slip no</label>
    <input type="text" id="slipNo" name="slipNo" value="${fn:escapeXml(emeaProjectSlip.slipNo)}" />
    <span class="hint"><fmt:message key="hint.slip-no" /></span>
  </div>
  <c:if test="${emeaProjectSlip.deductibleAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-slip.deductible-amount.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectSlip.portOfLoading gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-slip.port-of-loading.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaProjectSlip.lineCount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectSlip.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaProjectSlip.effectiveDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-slip.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaProjectSlip.slipNo == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectSlip.slipNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaProjectSlip.insuredName == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectSlip.insuredName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaProjectSlip.insuredName gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="emea-project-slip.insured-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaProjectSlip.deductibleAmount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectSlip.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaProjectSlip.createdBy gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-slip.created-by.notice" />
    </div>
  </c:if>
  <c:if test="${emeaProjectSlip.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-slip.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(emeaProjectSlip.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(emeaProjectSlip.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <c:if test="${emeaProjectSlip.currencyCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-project-slip.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(emeaProjectSlip.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(emeaProjectSlip.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(emeaProjectSlip.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(emeaProjectSlip.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaProjectSlip.statusCode == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectSlip.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaProjectSlip.deductibleAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="emea-project-slip.deductible-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaProjectSlip.createdBy == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectSlip.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${emeaProjectSlip.createdBy == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaProjectSlip.createdBy}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
