<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-cancellation-edit: inland cancellation after the broker amends the slip --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Cancellation" />
</jsp:include>
<div class="qnm-page qnm-inland-cancellation">
  <h1>Inland Cancellation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Cancellation no</th>
      <th>Inland ref</th>
      <th>Created ts</th>
      <th>Insured name</th>
      <th>Line count</th>
      <th>Rate pct</th>
      <th>Contact email</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandCancellationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.cancellationNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td class="num"><fmt:formatNumber value="${row.ratePct}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.contactEmail}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(inlandCancellation.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:if test="${inlandCancellation.inlandRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-cancellation.inland-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(inlandCancellation.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <c:if test="${inlandCancellation.portOfDischarge gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-cancellation.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCancellation.expiryDate gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-cancellation.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${inlandCancellation.effectiveDate gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-cancellation.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(inlandCancellation.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="cancellationNo">Cancellation no</label>
    <input type="text" id="cancellationNo" name="cancellationNo" value="${fn:escapeXml(inlandCancellation.cancellationNo)}" />
    <span class="hint"><fmt:message key="hint.cancellation-no" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandCancellation.cancelledFlag == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCancellation.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandCancellation.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-cancellation.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(inlandCancellation.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(inlandCancellation.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:choose>
    <c:when test="${inlandCancellation.inlandRef == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCancellation.inlandRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandCancellation.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-cancellation.line-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandCancellation.createdTs == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandCancellation.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandCancellation.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-cancellation.created-ts.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
