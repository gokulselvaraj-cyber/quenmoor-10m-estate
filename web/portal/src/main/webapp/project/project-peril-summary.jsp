<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-peril-summary: project peril when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Peril" />
</jsp:include>
<div class="qnm-page qnm-project-peril">
  <h1>Project Peril</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Peril no</th>
      <th>Project ref</th>
      <th>Settlement date</th>
      <th>Currency code</th>
      <th>Gross weight kg</th>
      <th>Vessel name</th>
      <th>Container count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectPerilList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.perilNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><fmt:formatDate value="${row.settlementDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.currencyCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${projectPeril.currencyCode gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-peril.currency-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(projectPeril.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${projectPeril.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-peril.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(projectPeril.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:choose>
    <c:when test="${projectPeril.perilNo == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectPeril.perilNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectPeril.createdTs == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectPeril.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectPeril.vesselName gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-peril.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectPeril.settlementDate == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectPeril.settlementDate}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
