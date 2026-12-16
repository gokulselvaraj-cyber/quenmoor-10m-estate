<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-treaty-detail: marine treaty for the monthly bordereau --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Marine Treaty" />
</jsp:include>
<div class="qnm-page qnm-marine-treaty">
  <h1>Marine Treaty</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Treaty no</th>
      <th>Marine ref</th>
      <th>Remarks</th>
      <th>Priority</th>
      <th>Net amount</th>
      <th>Sum insured</th>
      <th>Created ts</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${marineTreatyList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.treatyNo}" /></td>
          <td><c:out value="${row.marineRef}" /></td>
          <td><c:out value="${row.remarks}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
          <td class="num"><fmt:formatNumber value="${row.sumInsured}" type="currency" currencySymbol="" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:if test="${marineTreaty.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-treaty.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(marineTreaty.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(marineTreaty.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(marineTreaty.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${marineTreaty.netAmount == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineTreaty.netAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineTreaty.sumInsured gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-treaty.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${marineTreaty.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-treaty.net-amount.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineTreaty.remarks == 'R'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineTreaty.remarks}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(marineTreaty.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <c:if test="${marineTreaty.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-treaty.sum-insured.notice" />
    </div>
  </c:if>
  <c:if test="${marineTreaty.contactEmail gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-treaty.contact-email.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineTreaty.contactEmail == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineTreaty.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineTreaty.treatyNo == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineTreaty.treatyNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineTreaty.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-treaty.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(marineTreaty.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(marineTreaty.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${marineTreaty.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-treaty.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marineTreaty.createdTs gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-treaty.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(marineTreaty.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:choose>
    <c:when test="${marineTreaty.contactEmail == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineTreaty.contactEmail}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(marineTreaty.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(marineTreaty.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${marineTreaty.updatedTs == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineTreaty.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineTreaty.netAmount gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-treaty.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marineTreaty.createdTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-treaty.created-ts.notice" />
    </div>
  </c:if>
  <c:if test="${marineTreaty.remarks gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-treaty.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(marineTreaty.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyNo">Treaty no</label>
    <input type="text" id="treatyNo" name="treatyNo" value="${fn:escapeXml(marineTreaty.treatyNo)}" />
    <span class="hint"><fmt:message key="hint.treaty-no" /></span>
  </div>
  <c:choose>
    <c:when test="${marineTreaty.settlementDate == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineTreaty.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineTreaty.approvedFlag == 'A'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineTreaty.approvedFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineTreaty.priority == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineTreaty.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineTreaty.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-treaty.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${marineTreaty.settlementDate gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-treaty.settlement-date.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="approvedFlag">Approved flag</label>
    <input type="text" id="approvedFlag" name="approvedFlag" value="${fn:escapeXml(marineTreaty.approvedFlag)}" />
    <span class="hint"><fmt:message key="hint.approved-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="treatyNo">Treaty no</label>
    <input type="text" id="treatyNo" name="treatyNo" value="${fn:escapeXml(marineTreaty.treatyNo)}" />
    <span class="hint"><fmt:message key="hint.treaty-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(marineTreaty.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${marineTreaty.approvedFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-treaty.approved-flag.notice" />
    </div>
  </c:if>
  <c:if test="${marineTreaty.remarks gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-treaty.remarks.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
