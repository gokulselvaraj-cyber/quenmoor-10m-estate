<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-cession-list: project cession before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Cession" />
</jsp:include>
<div class="qnm-page qnm-project-cession">
  <h1>Project Cession</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Cession no</th>
      <th>Project ref</th>
      <th>Insured name</th>
      <th>Effective date</th>
      <th>Priority</th>
      <th>Expiry date</th>
      <th>Vessel name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectCessionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.cessionNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.insuredName}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.vesselName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="cessionNo">Cession no</label>
    <input type="text" id="cessionNo" name="cessionNo" value="${fn:escapeXml(projectCession.cessionNo)}" />
    <span class="hint"><fmt:message key="hint.cession-no" /></span>
  </div>
  <c:if test="${projectCession.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-cession.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="insuredName">Insured name</label>
    <input type="text" id="insuredName" name="insuredName" value="${fn:escapeXml(projectCession.insuredName)}" />
    <span class="hint"><fmt:message key="hint.insured-name" /></span>
  </div>
  <c:choose>
    <c:when test="${projectCession.vesselName == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectCession.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectCession.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="cessionNo">Cession no</label>
    <input type="text" id="cessionNo" name="cessionNo" value="${fn:escapeXml(projectCession.cessionNo)}" />
    <span class="hint"><fmt:message key="hint.cession-no" /></span>
  </div>
  <c:choose>
    <c:when test="${projectCession.effectiveDate == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectCession.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectCession.cessionNo == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectCession.cessionNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectCession.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-cession.expiry-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="netAmount">Net amount</label>
    <input type="text" id="netAmount" name="netAmount" value="${fn:escapeXml(projectCession.netAmount)}" />
    <span class="hint"><fmt:message key="hint.net-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(projectCession.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:choose>
    <c:when test="${projectCession.projectRef == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectCession.projectRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(projectCession.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <c:choose>
    <c:when test="${projectCession.effectiveDate == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectCession.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="expiryDate">Expiry date</label>
    <input type="text" id="expiryDate" name="expiryDate" value="${fn:escapeXml(projectCession.expiryDate)}" />
    <span class="hint"><fmt:message key="hint.expiry-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(projectCession.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${projectCession.expiryDate == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectCession.expiryDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(projectCession.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:choose>
    <c:when test="${projectCession.priority == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectCession.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectCession.reserveAmount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectCession.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${projectCession.netAmount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-cession.net-amount.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
