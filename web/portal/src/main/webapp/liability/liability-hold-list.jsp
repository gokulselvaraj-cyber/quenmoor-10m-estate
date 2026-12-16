<%@ page language="java" contentType="text/html; charset=UTF-8" pageEncoding="UTF-8" %>
<%@ taglib prefix="c" uri="jakarta.tags.core" %>
<%@ taglib prefix="fmt" uri="jakarta.tags.fmt" %>
<%@ taglib prefix="fn" uri="jakarta.tags.functions" %>
<%-- liability-hold-list: liability hold for the claims handler queue --%>
<jsp:include page="/WEB-INF/jspf/header.jspf">
    <jsp:param name="title" value="Liability Hold" />
</jsp:include>
<div class="qnm-page qnm-liability-hold">
  <h1>Liability Hold</h1>
  <table class="qnm-grid">
    <thead><tr>
      <th>Hold no</th>
      <th>Liability ref</th>
      <th>Lien flag</th>
      <th>Priority</th>
      <th>Updated ts</th>
      <th>Surveyor ref</th>
      <th>Port of loading</th>
    </tr></thead>
    <tbody>
      <c:forEach var="row" items="${liabilityHoldList}" varStatus="st">
        <tr class="${st.index % 2 == 0 ? 'even' : 'odd'}">
          <td><c:out value="${row.holdNo}" /></td>
          <td><c:out value="${row.liabilityRef}" /></td>
          <td><c:out value="${row.lienFlag}" /></td>
          <td><c:out value="${row.priority}" /></td>
          <td><fmt:formatDate value="${row.updatedTs}" pattern="dd MMM yyyy" /></td>
          <td><c:out value="${row.surveyorRef}" /></td>
          <td><c:out value="${row.portOfLoading}" /></td>
        </tr>
      </c:forEach>
    </tbody>
  </table>
  <c:choose>
    <c:when test="${liabilityHold.lienFlag == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityHold.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityHold.portOfLoading gt 0}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-hold.port-of-loading.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityHold.updatedTs == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityHold.updatedTs}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityHold.statusCode == 'C'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityHold.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityHold.holdNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-hold.hold-no.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(liabilityHold.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(liabilityHold.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:if test="${liabilityHold.holdNo gt 100000}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-hold.hold-no.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityHold.liabilityRef == 'C'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityHold.liabilityRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityHold.vesselName gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-hold.vessel-name.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityHold.vesselName == 'N'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityHold.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityHold.liabilityRef gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-hold.liability-ref.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityHold.holdNo == 'N'}">
      <span class="badge badge-ok">New</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityHold.holdNo}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityHold.surveyorRef == 'R'}">
      <span class="badge badge-ok">Active</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityHold.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="liabilityRef">Liability ref</label>
    <input type="text" id="liabilityRef" name="liabilityRef" value="${fn:escapeXml(liabilityHold.liabilityRef)}" />
    <span class="hint"><fmt:message key="hint.liability-ref" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityHold.surveyorRef == 'C'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityHold.surveyorRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityHold.lienFlag gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-hold.lien-flag.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityHold.statusCode == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityHold.statusCode}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityHold.portOfLoading == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityHold.portOfLoading}</span>
    </c:otherwise>
  </c:choose>
  <c:choose>
    <c:when test="${liabilityHold.liabilityRef == 'N'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityHold.liabilityRef}</span>
    </c:otherwise>
  </c:choose>
  <c:if test="${liabilityHold.liabilityRef gt 100}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-hold.liability-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="portOfLoading">Port of loading</label>
    <input type="text" id="portOfLoading" name="portOfLoading" value="${fn:escapeXml(liabilityHold.portOfLoading)}" />
    <span class="hint"><fmt:message key="hint.port-of-loading" /></span>
  </div>
  <c:choose>
    <c:when test="${liabilityHold.vesselName == 'R'}">
      <span class="badge badge-ok">Referred</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityHold.vesselName}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="vesselName">Vessel name</label>
    <input type="text" id="vesselName" name="vesselName" value="${fn:escapeXml(liabilityHold.vesselName)}" />
    <span class="hint"><fmt:message key="hint.vessel-name" /></span>
  </div>
  <c:if test="${liabilityHold.statusCode gt 100}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-hold.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityHold.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-hold.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityHold.statusCode gt 0}">
    <div class="qnm-alert qnm-alert-info">
      <fmt:message key="liability-hold.status-code.notice" />
    </div>
  </c:if>
  <c:choose>
    <c:when test="${liabilityHold.lienFlag == 'A'}">
      <span class="badge badge-ok">Closed</span>
    </c:when>
    <c:otherwise>
      <span class="badge">${liabilityHold.lienFlag}</span>
    </c:otherwise>
  </c:choose>
  <div class="qnm-field">
    <label for="liabilityRef">Liability ref</label>
    <input type="text" id="liabilityRef" name="liabilityRef" value="${fn:escapeXml(liabilityHold.liabilityRef)}" />
    <span class="hint"><fmt:message key="hint.liability-ref" /></span>
  </div>
  <c:if test="${liabilityHold.statusCode gt 5000}">
    <div class="qnm-alert qnm-alert-warn">
      <fmt:message key="liability-hold.status-code.notice" />
    </div>
  </c:if>
  <c:if test="${liabilityHold.surveyorRef gt 100}">
    <div class="qnm-alert qnm-alert-refer">
      <fmt:message key="liability-hold.surveyor-ref.notice" />
    </div>
  </c:if>
  <div class="qnm-field">
    <label for="lienFlag">Lien flag</label>
    <input type="text" id="lienFlag" name="lienFlag" value="${fn:escapeXml(liabilityHold.lienFlag)}" />
    <span class="hint"><fmt:message key="hint.lien-flag" /></span>
  </div>
  <div class="qnm-field">
    <label for="updatedTs">Updated ts</label>
    <input type="text" id="updatedTs" name="updatedTs" value="${fn:escapeXml(liabilityHold.updatedTs)}" />
    <span class="hint"><fmt:message key="hint.updated-ts" /></span>
  </div>
  <div class="qnm-field">
    <label for="statusCode">Status code</label>
    <input type="text" id="statusCode" name="statusCode" value="${fn:escapeXml(liabilityHold.statusCode)}" />
    <span class="hint"><fmt:message key="hint.status-code" /></span>
  </div>
</div>
<jsp:include page="/WEB-INF/jspf/footer.jspf" />
