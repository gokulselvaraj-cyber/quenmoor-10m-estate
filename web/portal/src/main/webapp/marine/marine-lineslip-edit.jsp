<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-lineslip-edit: marine lineslip before it reaches the ledger --%>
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
  <div class="qnm-field">
    <label for="containerCount">Container count</label>
    <input type="text" id="containerCount" name="containerCount" value="${fn:escapeXml(marineLineslip.containerCount)}" />
    <span class="hint"><fmt:message key="hint.container-count" /></span>
  </div>
  <c:if test="${marineLineslip.priority gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-lineslip.priority.notice" />
    </div>
  </c:if>
  <c:if test="${marineLineslip.remarks gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-lineslip.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${marineLineslip.priority gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-lineslip.priority.notice" />
    </div>
  </c:if>
  <c:if test="${marineLineslip.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-lineslip.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${marineLineslip.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-lineslip.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${marineLineslip.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-lineslip.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${marineLineslip.lineslipNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-lineslip.lineslip-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineLineslip.sumInsured == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineLineslip.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineLineslip.priority == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineLineslip.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineLineslip.marineRef gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-lineslip.marine-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineLineslip.marineRef == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineLineslip.marineRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineLineslip.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-lineslip.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(marineLineslip.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${marineLineslip.settlementDate gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-lineslip.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(marineLineslip.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(marineLineslip.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${marineLineslip.lineslipNo == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineLineslip.lineslipNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineLineslip.lineslipNo gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-lineslip.lineslip-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(marineLineslip.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:choose>
    <c:when test="${marineLineslip.settlementDate == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineLineslip.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineLineslip.lineCount == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineLineslip.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lineslipNo">Lineslip no</label>
    <input type="text" id="lineslipNo" name="lineslipNo" value="${fn:escapeXml(marineLineslip.lineslipNo)}" />
    <span class="hint"><fmt:message key="hint.lineslip-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(marineLineslip.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${marineLineslip.marineRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineLineslip.marineRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineLineslip.marineRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-lineslip.marine-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineLineslip.reserveAmount == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineLineslip.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(marineLineslip.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${marineLineslip.sumInsured gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-lineslip.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(marineLineslip.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${marineLineslip.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-lineslip.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${marineLineslip.reserveAmount gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-lineslip.reserve-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marineLineslip.containerCount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-lineslip.container-count.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineLineslip.containerCount == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineLineslip.containerCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineLineslip.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-lineslip.surveyor-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineLineslip.settlementDate == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineLineslip.settlementDate}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
