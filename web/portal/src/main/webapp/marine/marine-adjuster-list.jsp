<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-adjuster-list: marine adjuster for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Adjuster" />
</jsp:include>
<div class="qnm-page qnm-marine-adjuster">
  <h1>Marine Adjuster</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Adjuster no</th>
      <th>Marine ref</th>
      <th>Container count</th>
      <th>Created ts</th>
      <th>Treaty ref</th>
      <th>Surveyor ref</th>
      <th>Reserve amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineAdjusterList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.adjusterNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.containerCount}" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${marineAdjuster.containerCount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineAdjuster.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(marineAdjuster.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(marineAdjuster.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${marineAdjuster.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-adjuster.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineAdjuster.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-adjuster.created-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineAdjuster.adjusterNo == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineAdjuster.adjusterNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineAdjuster.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-adjuster.container-count.notice" />
    </div>
  </c:if>
  <c:if test="${marineAdjuster.marineRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-adjuster.marine-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineAdjuster.adjusterNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-adjuster.adjuster-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(marineAdjuster.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <c:if test="${marineAdjuster.marineRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-adjuster.marine-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineAdjuster.ratePct gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-adjuster.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${marineAdjuster.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-adjuster.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(marineAdjuster.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${marineAdjuster.adjusterNo gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-adjuster.adjuster-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(marineAdjuster.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${marineAdjuster.adjusterNo == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineAdjuster.adjusterNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineAdjuster.reserveAmount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-adjuster.reserve-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="adjusterNo">Adjuster no</label>
    <input type="text" id="adjusterNo" name="adjusterNo" value="${fn:escapeXml(marineAdjuster.adjusterNo)}" />
    <span class="hint"><fmt:message key="hint.adjuster-no" /></span>
  </div>
  <c:if test="${marineAdjuster.containerCount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-adjuster.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineAdjuster.containerCount == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineAdjuster.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineAdjuster.ratePct == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineAdjuster.ratePct}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineAdjuster.adjusterNo gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-adjuster.adjuster-no.notice" />
    </div>
  </c:if>
  <c:if test="${marineAdjuster.surveyorRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-adjuster.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineAdjuster.adjusterNo gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-adjuster.adjuster-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(marineAdjuster.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(marineAdjuster.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:choose>
    <c:when test="${marineAdjuster.adjusterNo == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineAdjuster.adjusterNo}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
