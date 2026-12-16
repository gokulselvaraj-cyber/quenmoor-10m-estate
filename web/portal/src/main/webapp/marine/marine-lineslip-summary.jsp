<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-lineslip-summary: marine lineslip ahead of the audit cut-off --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Lineslip" />
</jsp:include>
<div class="qnm-page qnm-marine-lineslip">
  <h1>Marine Lineslip</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Lineslip no</th>
      <th>Marine ref</th>
      <th>Line count</th>
      <th>Remarks</th>
      <th>Surveyor ref</th>
      <th>Sum insured</th>
      <th>Container count</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineLineslipList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.lineslipNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.containerCount}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${marineLineslip.remarks == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineLineslip.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineLineslip.remarks == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineLineslip.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineLineslip.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-lineslip.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${marineLineslip.surveyorRef gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-lineslip.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineLineslip.lineCount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineLineslip.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineLineslip.lineslipNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-lineslip.lineslip-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(marineLineslip.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(marineLineslip.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:if test="${marineLineslip.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-lineslip.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(marineLineslip.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:choose>
    <c:when test="${marineLineslip.containerCount == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineLineslip.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineLineslip.priority == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineLineslip.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineLineslip.containerCount == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineLineslip.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lineslipNo">Lineslip no</label>
    <input type="text" id="lineslipNo" name="lineslipNo" value="${fn:escapeXml(marineLineslip.lineslipNo)}" />
    <span class="hint"><fmt:message key="hint.lineslip-no" /></span>
  </div>
  <c:if test="${marineLineslip.priority gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-lineslip.priority.notice" />
    </div>
  </c:if>
  <c:if test="${marineLineslip.marineRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-lineslip.marine-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineLineslip.priority gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-lineslip.priority.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineLineslip.reserveAmount == 'R'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineLineslip.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineLineslip.reserveAmount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineLineslip.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineLineslip.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-lineslip.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(marineLineslip.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${marineLineslip.containerCount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineLineslip.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(marineLineslip.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
  <c:choose>
    <c:when test="${marineLineslip.lineslipNo == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineLineslip.lineslipNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineLineslip.priority gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-lineslip.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(marineLineslip.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${marineLineslip.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-lineslip.settlement-date.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineLineslip.lineCount == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineLineslip.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineLineslip.lineslipNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-lineslip.lineslip-no.notice" />
    </div>
  </c:if>
  <c:if test="${marineLineslip.priority gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-lineslip.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(marineLineslip.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${marineLineslip.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-lineslip.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${marineLineslip.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-lineslip.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="sumInsured">Sum insured</label>
    <input type="text" id="sumInsured" name="sumInsured" value="${fn:escapeXml(marineLineslip.sumInsured)}" />
    <span class="hint"><fmt:message key="hint.sum-insured" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
