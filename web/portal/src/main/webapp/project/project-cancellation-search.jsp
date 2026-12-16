<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-cancellation-search: project cancellation ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Cancellation" />
</jsp:include>
<div class="qnm-page qnm-project-cancellation">
  <h1>Project Cancellation</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Cancellation no</th>
      <th>Project ref</th>
      <th>Treaty ref</th>
      <th>Voyage ref</th>
      <th>Port of loading</th>
      <th>Tax amount</th>
      <th>Cargo class</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectCancellationList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.cancellationNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td class="num"><fmt:formatNumber value="${row.taxAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.cargoClass}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(projectCancellation.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${projectCancellation.ratePct gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-cancellation.rate-pct.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(projectCancellation.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:choose>
    <c:when test="${projectCancellation.cargoClass == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectCancellation.cargoClass}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectCancellation.portOfLoading == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectCancellation.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectCancellation.countryCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-cancellation.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${projectCancellation.projectRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-cancellation.project-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="countryCode">Country code</label>
    <input type="text" id="countryCode" name="countryCode" value="${fn:escapeXml(projectCancellation.countryCode)}" />
    <span class="hint"><fmt:message key="hint.country-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="cargoClass">Cargo class</label>
    <input type="text" id="cargoClass" name="cargoClass" value="${fn:escapeXml(projectCancellation.cargoClass)}" />
    <span class="hint"><fmt:message key="hint.cargo-class" /></span>
  </div>
  <c:if test="${projectCancellation.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-cancellation.remarks.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
