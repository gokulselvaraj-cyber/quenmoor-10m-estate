<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- project-exclusion-edit: project exclusion when the vessel changes flag --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Project Exclusion" />
</jsp:include>
<div class="qnm-page qnm-project-exclusion">
  <h1>Project Exclusion</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Exclusion no</th>
      <th>Project ref</th>
      <th>Line count</th>
      <th>Treaty ref</th>
      <th>Port of discharge</th>
      <th>Effective date</th>
      <th>Vessel name</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${projectExclusionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.exclusionNo}" /></td>
          <td><c:out value="${row.projectRef}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.vesselName}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${projectExclusion.treatyRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectExclusion.treatyRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="exclusionNo">Exclusion no</label>
    <input type="text" id="exclusionNo" name="exclusionNo" value="${fn:escapeXml(projectExclusion.exclusionNo)}" />
    <span class="hint"><fmt:message key="hint.exclusion-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="projectRef">Project ref</label>
    <input type="text" id="projectRef" name="projectRef" value="${fn:escapeXml(projectExclusion.projectRef)}" />
    <span class="hint"><fmt:message key="hint.project-ref" /></span>
  </div>
  <c:if test="${projectExclusion.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-exclusion.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${projectExclusion.exclusionNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-exclusion.exclusion-no.notice" />
    </div>
  </c:if>
  <c:if test="${projectExclusion.effectiveDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-exclusion.effective-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectExclusion.portOfDischarge == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectExclusion.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectExclusion.portOfDischarge == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectExclusion.portOfDischarge}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${projectExclusion.vesselName == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectExclusion.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="exclusionNo">Exclusion no</label>
    <input type="text" id="exclusionNo" name="exclusionNo" value="${fn:escapeXml(projectExclusion.exclusionNo)}" />
    <span class="hint"><fmt:message key="hint.exclusion-no" /></span>
  </div>
  <c:if test="${projectExclusion.exclusionNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="project-exclusion.exclusion-no.notice" />
    </div>
  </c:if>
  <c:if test="${projectExclusion.treatyRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="project-exclusion.treaty-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${projectExclusion.vesselName == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${projectExclusion.vesselName}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
