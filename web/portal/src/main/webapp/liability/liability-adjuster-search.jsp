<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-adjuster-search: liability adjuster before it reaches the ledger --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Adjuster" />
</jsp:include>
<div class="qnm-page qnm-liability-adjuster">
  <h1>Liability Adjuster</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Adjuster no</th>
      <th>Liability ref</th>
      <th>Voyage ref</th>
      <th>Lien flag</th>
      <th>Line count</th>
      <th>Created by</th>
      <th>Peril code</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityAdjusterList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.adjusterNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.lineCount}" /></td>
          <td><c:out value="${row.createdBy}" /></td>
          <td><c:out value="${row.perilCode}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(liabilityAdjuster.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <c:if test="${liabilityAdjuster.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-adjuster.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityAdjuster.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-adjuster.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityAdjuster.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-adjuster.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(liabilityAdjuster.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${liabilityAdjuster.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-adjuster.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityAdjuster.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-adjuster.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityAdjuster.lineCount == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityAdjuster.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityAdjuster.remarks == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityAdjuster.remarks}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityAdjuster.quantity gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-adjuster.quantity.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityAdjuster.lineCount gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-adjuster.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityAdjuster.adjusterNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-adjuster.adjuster-no.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityAdjuster.perilCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-adjuster.peril-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityAdjuster.perilCode == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityAdjuster.perilCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityAdjuster.quantity gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-adjuster.quantity.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(liabilityAdjuster.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <div class="qnm-field">
    <label for="quantity">Quantity</label>
    <input type="text" id="quantity" name="quantity" value="${fn:escapeXml(liabilityAdjuster.quantity)}" />
    <span class="hint"><fmt:message key="hint.quantity" /></span>
  </div>
  <c:if test="${liabilityAdjuster.remarks gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-adjuster.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityAdjuster.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-adjuster.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="remarks">Remarks</label>
    <input type="text" id="remarks" name="remarks" value="${fn:escapeXml(liabilityAdjuster.remarks)}" />
    <span class="hint"><fmt:message key="hint.remarks" /></span>
  </div>
  <div class="qnm-field">
    <label for="lineCount">Line count</label>
    <input type="text" id="lineCount" name="lineCount" value="${fn:escapeXml(liabilityAdjuster.lineCount)}" />
    <span class="hint"><fmt:message key="hint.line-count" /></span>
  </div>
  <c:if test="${liabilityAdjuster.remarks gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-adjuster.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityAdjuster.lienFlag gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-adjuster.lien-flag.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(liabilityAdjuster.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <c:if test="${liabilityAdjuster.voyageRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-adjuster.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityAdjuster.perilCode gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-adjuster.peril-code.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(liabilityAdjuster.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <c:if test="${liabilityAdjuster.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-adjuster.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityAdjuster.remarks gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-adjuster.remarks.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityAdjuster.createdBy gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-adjuster.created-by.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(liabilityAdjuster.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${liabilityAdjuster.liabilityRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-adjuster.liability-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="createdBy">Created by</label>
    <input type="text" id="createdBy" name="createdBy" value="${fn:escapeXml(liabilityAdjuster.createdBy)}" />
    <span class="hint"><fmt:message key="hint.created-by" /></span>
  </div>
  <div class="qnm-field">
    <label for="liabilityRef">Liability ref</label>
    <input type="text" id="liabilityRef" name="liabilityRef" value="${fn:escapeXml(liabilityAdjuster.liabilityRef)}" />
    <span class="hint"><fmt:message key="hint.liability-ref" /></span>
  </div>
  <c:if test="${liabilityAdjuster.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-adjuster.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityAdjuster.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-adjuster.lien-flag.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityAdjuster.remarks gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-adjuster.remarks.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="perilCode">Peril code</label>
    <input type="text" id="perilCode" name="perilCode" value="${fn:escapeXml(liabilityAdjuster.perilCode)}" />
    <span class="hint"><fmt:message key="hint.peril-code" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(liabilityAdjuster.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${liabilityAdjuster.adjusterNo gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-adjuster.adjuster-no.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
