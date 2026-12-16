<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- marine-treaty-summary: marine treaty for the quarter-end accrual --%>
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
  <c:if test="${marineTreaty.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-treaty.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="marineRef">Marine ref</label>
    <input type="text" id="marineRef" name="marineRef" value="${fn:escapeXml(marineTreaty.marineRef)}" />
    <span class="hint"><fmt:message key="hint.marine-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(marineTreaty.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:choose>
    <c:when test="${marineTreaty.priority == 'A'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineTreaty.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineTreaty.sumInsured gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-treaty.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(marineTreaty.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(marineTreaty.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <c:if test="${marineTreaty.treatyNo gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-treaty.treaty-no.notice" />
    </div>
  </c:if>
  <c:if test="${marineTreaty.sumInsured gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-treaty.sum-insured.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(marineTreaty.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:if test="${marineTreaty.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-treaty.net-amount.notice" />
    </div>
  </c:if>
  <c:if test="${marineTreaty.treatyNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-treaty.treaty-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyNo">Treaty no</label>
    <input type="text" id="treatyNo" name="treatyNo" value="${fn:escapeXml(marineTreaty.treatyNo)}" />
    <span class="hint"><fmt:message key="hint.treaty-no" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(marineTreaty.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${marineTreaty.voyageRef == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineTreaty.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineTreaty.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-treaty.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(marineTreaty.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${marineTreaty.createdTs gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-treaty.created-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(marineTreaty.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:choose>
    <c:when test="${marineTreaty.createdTs == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineTreaty.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="treatyNo">Treaty no</label>
    <input type="text" id="treatyNo" name="treatyNo" value="${fn:escapeXml(marineTreaty.treatyNo)}" />
    <span class="hint"><fmt:message key="hint.treaty-no" /></span>
  </div>
  <c:choose>
    <c:when test="${marineTreaty.voyageRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineTreaty.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="treatyNo">Treaty no</label>
    <input type="text" id="treatyNo" name="treatyNo" value="${fn:escapeXml(marineTreaty.treatyNo)}" />
    <span class="hint"><fmt:message key="hint.treaty-no" /></span>
  </div>
  <c:if test="${marineTreaty.updatedTs gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-treaty.updated-ts.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(marineTreaty.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${marineTreaty.voyageRef == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineTreaty.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(marineTreaty.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:if test="${marineTreaty.updatedTs gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-treaty.updated-ts.notice" />
    </div>
  </c:if>
  <c:if test="${marineTreaty.remarks gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-treaty.remarks.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${marineTreaty.priority == 'A'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineTreaty.priority}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${marineTreaty.remarks gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-treaty.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${marineTreaty.netAmount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="marine-treaty.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="settlementDate">Settlement date</label>
    <input type="text" id="settlementDate" name="settlementDate" value="${fn:escapeXml(marineTreaty.settlementDate)}" />
    <span class="hint"><fmt:message key="hint.settlement-date" /></span>
  </div>
  <c:if test="${marineTreaty.priority gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="marine-treaty.priority.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(marineTreaty.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:choose>
    <c:when test="${marineTreaty.sumInsured == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineTreaty.sumInsured}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${marineTreaty.settlementDate == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${marineTreaty.settlementDate}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="createdTs">Created ts</label>
    <input type="text" id="createdTs" name="createdTs" value="${fn:escapeXml(marineTreaty.createdTs)}" />
    <span class="hint"><fmt:message key="hint.created-ts" /></span>
  </div>
  <c:if test="${marineTreaty.treatyNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="marine-treaty.treaty-no.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
