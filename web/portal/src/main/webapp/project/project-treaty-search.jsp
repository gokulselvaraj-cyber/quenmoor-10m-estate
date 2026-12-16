<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-treaty-search: project treaty before it reaches the ledger --%>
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
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(projectTreaty.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${projectTreaty.treatyNo gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-treaty.treaty-no.notice" />
    </div>
  </c:if>
  <c:if test="${projectTreaty.countryCode gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-treaty.country-code.notice" />
    </div>
  </c:if>
  <c:if test="${projectTreaty.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-treaty.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(projectTreaty.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(projectTreaty.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${projectTreaty.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-treaty.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(projectTreaty.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${projectTreaty.treatyNo gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-treaty.treaty-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectTreaty.containerCount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectTreaty.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectTreaty.grossAmount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectTreaty.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectTreaty.projectRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectTreaty.projectRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectTreaty.quantity gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-treaty.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(projectTreaty.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(projectTreaty.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(projectTreaty.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${projectTreaty.remarks == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectTreaty.remarks}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(projectTreaty.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${projectTreaty.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-treaty.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${projectTreaty.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-treaty.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${projectTreaty.projectRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-treaty.project-ref.notice" />
    </div>
  </c:if>
  <c:if test="${projectTreaty.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-treaty.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${projectTreaty.projectRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-treaty.project-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="taxAmount">Tax amount</label>
    <input type="text" id="taxAmount" name="taxAmount" value="${fn:escapeXml(projectTreaty.taxAmount)}" />
    <span class="hint"><fmt:message key="hint.tax-amount" /></span>
  </div>
  <c:if test="${projectTreaty.vesselName gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-treaty.vessel-name.notice" />
    </div>
  </c:if>
  <c:if test="${projectTreaty.lienFlag gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="project-treaty.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${projectTreaty.containerCount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-treaty.container-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectTreaty.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${projectTreaty.projectRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectTreaty.projectRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(projectTreaty.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:choose>
    <c:when test="${projectTreaty.grossAmount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectTreaty.grossAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectTreaty.treatyNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-treaty.treaty-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(projectTreaty.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:choose>
    <c:when test="${projectTreaty.vesselName == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectTreaty.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectTreaty.containerCount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectTreaty.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectTreaty.taxAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-treaty.tax-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectTreaty.projectRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectTreaty.projectRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(projectTreaty.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
