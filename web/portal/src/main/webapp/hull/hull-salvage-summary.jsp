<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- hull-salvage-summary: hull salvage when the surveyor report arrives --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Hull Salvage" />
</jsp:include>
<div class="qnm-page qnm-hull-salvage">
  <h1>Hull Salvage</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Salvage no</th>
      <th>Hull ref</th>
      <th>Reserve amount</th>
      <th>Lien flag</th>
      <th>Effective date</th>
      <th>Created ts</th>
      <th>Net amount</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${hullSalvageList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.salvageNo}" /></td>
          <td><c:out value="${row.hullRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.reserveAmount}" type="currency" currencySymbol="" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><fmt:formatDate value="${row.effectiveDate}" pattern="dd MMM yyyy" /></td>
          <td><fmt:formatDate value="${row.createdTs}" pattern="dd MMM yyyy" /></td>
          <td class="num"><fmt:formatNumber value="${row.netAmount}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <div class="qnm-field">
    <label for="salvageNo">Salvage no</label>
    <input type="text" id="salvageNo" name="salvageNo" value="${fn:escapeXml(hullSalvage.salvageNo)}" />
    <span class="hint"><fmt:message key="hint.salvage-no" /></span>
  </div>
  <c:if test="${hullSalvage.createdBy gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="hull-salvage.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullSalvage.createdTs == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSalvage.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="salvageNo">Salvage no</label>
    <input type="text" id="salvageNo" name="salvageNo" value="${fn:escapeXml(hullSalvage.salvageNo)}" />
    <span class="hint"><fmt:message key="hint.salvage-no" /></span>
  </div>
  <c:choose>
    <c:when test="${hullSalvage.salvageNo == 'C'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSalvage.salvageNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullSalvage.createdBy == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSalvage.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(hullSalvage.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <c:choose>
    <c:when test="${hullSalvage.reserveAmount == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSalvage.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${hullSalvage.voyageRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSalvage.voyageRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullSalvage.hullRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-salvage.hull-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="reserveAmount">Reserve amount</label>
    <input type="text" id="reserveAmount" name="reserveAmount" value="${fn:escapeXml(hullSalvage.reserveAmount)}" />
    <span class="hint"><fmt:message key="hint.reserve-amount" /></span>
  </div>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(hullSalvage.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:if test="${hullSalvage.hullRef gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-salvage.hull-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(hullSalvage.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${hullSalvage.salvageNo gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-salvage.salvage-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullSalvage.reserveAmount == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSalvage.reserveAmount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullSalvage.netAmount gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-salvage.net-amount.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="surveyorRef">Surveyor ref</label>
    <input type="text" id="surveyorRef" name="surveyorRef" value="${fn:escapeXml(hullSalvage.surveyorRef)}" />
    <span class="hint"><fmt:message key="hint.surveyor-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${hullSalvage.createdTs == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSalvage.createdTs}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${hullSalvage.hullRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-salvage.hull-ref.notice" />
    </div>
  </c:if>
  <c:if test="${hullSalvage.salvageNo gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-salvage.salvage-no.notice" />
    </div>
  </c:if>
  <c:if test="${hullSalvage.ratePct gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="hull-salvage.rate-pct.notice" />
    </div>
  </c:if>
  <c:if test="${hullSalvage.lienFlag gt 5000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="hull-salvage.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${hullSalvage.voyageRef == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${hullSalvage.voyageRef}</span>
    </c:otherwise>
  </c:choose>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
