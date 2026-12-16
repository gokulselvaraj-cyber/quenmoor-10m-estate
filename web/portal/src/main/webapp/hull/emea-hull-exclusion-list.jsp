<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- emea-hull-exclusion-list: emea hull exclusion for the nightly close --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Emea Hull Exclusion" />
</jsp:include>
<div class="qnm-page qnm-emea-hull-exclusion">
  <h1>Emea Hull Exclusion</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Exclusion no</th>
      <th>Hull ref</th>
      <th>Port of discharge</th>
      <th>Voyage ref</th>
      <th>Vessel name</th>
      <th>Line count</th>
      <th>Expiry date</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${emeaHullExclusionList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.exclusionNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td><c:out value="${row.portOfDischarge}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.vesselName}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><fmt:formatDate value="${row.expiryDate}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${emeaHullExclusion.hullRef == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullExclusion.hullRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="ratePct">Rate pct</label>
    <input type="text" id="ratePct" name="ratePct" value="${fn:escapeXml(emeaHullExclusion.ratePct)}" />
    <span class="hint"><fmt:message key="hint.rate-pct" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(emeaHullExclusion.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:choose>
    <c:when test="${emeaHullExclusion.voyageRef == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullExclusion.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaHullExclusion.priority gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-hull-exclusion.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(emeaHullExclusion.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${emeaHullExclusion.expiryDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-hull-exclusion.expiry-date.notice" />
    </div>
  </c:if>
  <c:if test="${emeaHullExclusion.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-hull-exclusion.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${emeaHullExclusion.hullRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${emeaHullExclusion.hullRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${emeaHullExclusion.priority gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="emea-hull-exclusion.priority.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
