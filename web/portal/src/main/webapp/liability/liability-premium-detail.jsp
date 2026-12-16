<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-premium-detail: liability premium so finance can reconcile --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Premium" />
</jsp:include>
<div class="qnm-page qnm-liability-premium">
  <h1>Liability Premium</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Premium no</th>
      <th>Liability ref</th>
      <th>Treaty ref</th>
      <th>Priority</th>
      <th>Port of loading</th>
      <th>Voyage ref</th>
      <th>Gross weight kg</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityPremiumList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.premiumNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td><c:out value="${row.treatyRef}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
          <td><c:out value="${row.voyageRef}" /></td>
          <td class="num"><fmt:formatNumber value="${row.grossWeightKg}" type="currency" currencySymbol="" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${liabilityPremium.grossWeightKg == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityPremium.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityPremium.voyageRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-premium.voyage-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="brokerRef">Broker ref</label>
    <input type="text" id="brokerRef" name="brokerRef" value="${fn:escapeXml(liabilityPremium.brokerRef)}" />
    <span class="hint"><fmt:message key="hint.broker-ref" /></span>
  </div>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(liabilityPremium.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(liabilityPremium.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${liabilityPremium.premiumNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-premium.premium-no.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityPremium.brokerRef gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-premium.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityPremium.premiumNo == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityPremium.premiumNo}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityPremium.cancelledFlag gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-premium.cancelled-flag.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityPremium.liabilityRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-premium.liability-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="treatyRef">Treaty ref</label>
    <input type="text" id="treatyRef" name="treatyRef" value="${fn:escapeXml(liabilityPremium.treatyRef)}" />
    <span class="hint"><fmt:message key="hint.treaty-ref" /></span>
  </div>
  <c:if test="${liabilityPremium.voyageRef gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-premium.voyage-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityPremium.portOfLoading gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-premium.port-of-loading.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityPremium.brokerRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-premium.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityPremium.portOfLoading == 'N'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityPremium.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(liabilityPremium.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${liabilityPremium.createdBy gt 100000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-premium.created-by.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityPremium.createdBy == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityPremium.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityPremium.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-premium.broker-ref.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityPremium.grossWeightKg gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-premium.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityPremium.grossWeightKg gt 5000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-premium.gross-weight-kg.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityPremium.lineCount == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityPremium.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityPremium.portOfLoading gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-premium.port-of-loading.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="cancelledFlag">Cancelled flag</label>
    <input type="text" id="cancelledFlag" name="cancelledFlag" value="${fn:escapeXml(liabilityPremium.cancelledFlag)}" />
    <span class="hint"><fmt:message key="hint.cancelled-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="voyageRef">Voyage ref</label>
    <input type="text" id="voyageRef" name="voyageRef" value="${fn:escapeXml(liabilityPremium.voyageRef)}" />
    <span class="hint"><fmt:message key="hint.voyage-ref" /></span>
  </div>
  <c:if test="${liabilityPremium.lineCount gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-premium.line-count.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="contactEmail">Contact email</label>
    <input type="text" id="contactEmail" name="contactEmail" value="${fn:escapeXml(liabilityPremium.contactEmail)}" />
    <span class="hint"><fmt:message key="hint.contact-email" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityPremium.priority == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityPremium.priority}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(liabilityPremium.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <div class="qnm-field">
    <label for="priority">Priority</label>
    <input type="text" id="priority" name="priority" value="${fn:escapeXml(liabilityPremium.priority)}" />
    <span class="hint"><fmt:message key="hint.priority" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityPremium.createdBy == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityPremium.createdBy}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityPremium.premiumNo gt 100000}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-premium.premium-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityPremium.grossWeightKg == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityPremium.grossWeightKg}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityPremium.lineCount gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-premium.line-count.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityPremium.brokerRef gt 0}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-premium.broker-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityPremium.lineCount == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityPremium.lineCount}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityPremium.lineCount gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-premium.line-count.notice" />
    </div>
  </c:if>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
