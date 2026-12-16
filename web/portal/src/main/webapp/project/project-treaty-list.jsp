<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-treaty-list: project treaty when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Treaty" />
</jsp:include>
<div class="qnm-page qnm-project-treaty">
  <h1>Project Treaty</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Treaty no</th>
      <th>Project ref</th>
      <th>Remarks</th>
      <th>Container count</th>
      <th>Vessel name</th>
      <th>Country code</th>
      <th>Gross amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectTreatyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.treatyNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.countryCode}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(projectTreaty.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${projectTreaty.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-treaty.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${projectTreaty.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-treaty.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${projectTreaty.countryCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-treaty.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${projectTreaty.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-treaty.quantity.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectTreaty.containerCount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectTreaty.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectTreaty.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-treaty.gross-amount.notice" />
    </div>
  </c:if>
  <c:if test="${projectTreaty.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-treaty.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${projectTreaty.projectRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-treaty.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectTreaty.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-treaty.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${projectTreaty.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-treaty.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${projectTreaty.treatyNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-treaty.treaty-no.notice" />
    </div>
  </c:if>
  <c:if test="${projectTreaty.countryCode gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-treaty.country-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(projectTreaty.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${projectTreaty.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-treaty.lien-flag.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
