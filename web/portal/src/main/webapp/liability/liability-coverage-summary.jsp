<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-coverage-summary: liability coverage for sanction screening --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Coverage" />
</jsp:include>
<div class="qnm-page qnm-liability-coverage">
  <h1>Liability Coverage</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Coverage no</th>
      <th>Liability ref</th>
      <th>Effective date</th>
      <th>Remarks</th>
      <th>Status code</th>
      <th>Broker ref</th>
      <th>Cancelled flag</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityCoverageList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.coverageNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.statusCode}" /></td>
          <td><c:out value="${row.brokerRef}" /></td>
          <td><c:out value="${row.cancelledFlag}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${liabilityCoverage.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-coverage.updated-ts.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityCoverage.coverageNo == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCoverage.coverageNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityCoverage.voyageRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCoverage.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityCoverage.cancelledFlag == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCoverage.cancelledFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(liabilityCoverage.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(liabilityCoverage.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${liabilityCoverage.remarks gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-coverage.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCoverage.effectiveDate gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-coverage.effective-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(liabilityCoverage.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityCoverage.remarks == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCoverage.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityCoverage.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-coverage.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(liabilityCoverage.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${liabilityCoverage.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-coverage.status-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="effectiveDate">Effective date</label>
    <input type="text" id="effectiveDate" name="effectiveDate" value="${fn:escapeXml(liabilityCoverage.effectiveDate)}" />
    <span class="hint"><fmt:message key="hint.effective-date" /></span>
  </div>
  <div class="qnm-field">
    <label for="liabilityRef">Liability ref</label>
    <input type="text" id="liabilityRef" name="liabilityRef" value="${fn:escapeXml(liabilityCoverage.liabilityRef)}" />
    <span class="hint"><fmt:message key="hint.liability-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="liabilityRef">Liability ref</label>
    <input type="text" id="liabilityRef" name="liabilityRef" value="${fn:escapeXml(liabilityCoverage.liabilityRef)}" />
    <span class="hint"><fmt:message key="hint.liability-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(liabilityCoverage.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <c:if test="${liabilityCoverage.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-coverage.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCoverage.remarks gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-coverage.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCoverage.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-coverage.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityCoverage.voyageRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCoverage.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(liabilityCoverage.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${liabilityCoverage.remarks gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-coverage.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCoverage.coverageNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-coverage.coverage-no.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityCoverage.liabilityRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-coverage.liability-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityCoverage.liabilityRef == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCoverage.liabilityRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityCoverage.grossAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-coverage.gross-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="coverageNo">Coverage no</label>
    <input type="text" id="coverageNo" name="coverageNo" value="${fn:escapeXml(liabilityCoverage.coverageNo)}" />
    <span class="hint"><fmt:message key="hint.coverage-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="grossAmount">Gross amount</label>
    <input type="text" id="grossAmount" name="grossAmount" value="${fn:escapeXml(liabilityCoverage.grossAmount)}" />
    <span class="hint"><fmt:message key="hint.gross-amount" /></span>
  </div>
  <c:if test="${liabilityCoverage.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-coverage.voyage-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityCoverage.voyageRef == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCoverage.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(liabilityCoverage.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(liabilityCoverage.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityCoverage.effectiveDate == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityCoverage.effectiveDate}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
