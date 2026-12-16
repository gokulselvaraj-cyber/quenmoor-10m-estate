<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- inland-exclusion-list: inland exclusion so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Inland Exclusion" />
</jsp:include>
<div class="qnm-page qnm-inland-exclusion">
  <h1>Inland Exclusion</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Exclusion no</th>
      <th>Inland ref</th>
      <th>Surveyor ref</th>
      <th>Priority</th>
      <th>Currency code</th>
      <th>Status code</th>
      <th>Insured name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${inlandExclusionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.exclusionNo}" /></td>
          <td><c:out value="${row.inlandRef}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${inlandExclusion.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-exclusion.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${inlandExclusion.brokerRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="inland-exclusion.broker-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="currencyCode">Currency code</label>
    <input type="text" id="currencyCode" name="currencyCode" value="${fn:escapeXml(inlandExclusion.currencyCode)}" />
    <span class="hint"><fmt:message key="hint.currency-code" /></span>
  </div>
  <c:if test="${inlandExclusion.priority gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-exclusion.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="exclusionNo">Exclusion no</label>
    <input type="text" id="exclusionNo" name="exclusionNo" value="${fn:escapeXml(inlandExclusion.exclusionNo)}" />
    <span class="hint"><fmt:message key="hint.exclusion-no" /></span>
  </div>
  <c:if test="${inlandExclusion.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="inland-exclusion.country-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${inlandExclusion.priority == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${inlandExclusion.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${inlandExclusion.priority gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="inland-exclusion.priority.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
