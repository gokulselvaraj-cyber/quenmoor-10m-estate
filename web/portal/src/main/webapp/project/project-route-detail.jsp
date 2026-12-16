<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-route-detail: project route for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Route" />
</jsp:include>
<div class="qnm-page qnm-project-route">
  <h1>Project Route</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Route no</th>
      <th>Project ref</th>
      <th>Deductible amount</th>
      <th>Gross weight kg</th>
      <th>Gross amount</th>
      <th>Remarks</th>
      <th>Port of loading</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectRouteList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.routeNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.deductibleAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${projectRoute.deductibleAmount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRoute.deductibleAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="routeNo">Route no</label>
    <input type="text" id="routeNo" name="routeNo" value="${fn:escapeXml(projectRoute.routeNo)}" />
    <span class="hint"><fmt:message key="hint.route-no" /></span>
  </div>
  <c:choose>
    <c:when test="${projectRoute.remarks == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRoute.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectRoute.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-route.port-of-discharge.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(projectRoute.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:choose>
    <c:when test="${projectRoute.taxAmount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRoute.taxAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(projectRoute.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${projectRoute.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-route.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectRoute.portOfLoading == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRoute.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectRoute.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <c:if test="${projectRoute.grossWeightKg gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-route.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectRoute.grossAmount == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRoute.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectRoute.routeNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-route.route-no.notice" />
    </div>
  </c:if>
  <c:if test="${projectRoute.portOfDischarge gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-route.port-of-discharge.notice" />
    </div>
  </c:if>
  <c:if test="${projectRoute.remarks gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-route.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(projectRoute.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectRoute.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <c:if test="${projectRoute.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-route.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectRoute.portOfDischarge == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRoute.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectRoute.taxAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-route.tax-amount.notice" />
    </div>
  </c:if>
  <c:if test="${projectRoute.projectRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-route.project-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfDischarge">Port of discharge</label>
    <input type="text" id="portOfDischarge" name="portOfDischarge" value="${fn:escapeXml(projectRoute.portOfDischarge)}" />
    <span class="hint"><fmt:message key="hint.port-of-discharge" /></span>
  </div>
  <c:if test="${projectRoute.portOfLoading gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-route.port-of-loading.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectRoute.routeNo == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectRoute.routeNo}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
